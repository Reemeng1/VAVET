import os
import re
import sys
import time
from pathlib import Path

if "SUMO_HOME" in os.environ:
    sys.path.append(os.path.join(os.environ["SUMO_HOME"], "tools"))

import traci

ROOT = Path.home() / "vanet"
CONFIG = ROOT / "sim.sumocfg"

LOG = (
    Path.home()
    / "vanet-backups/scalability-upgrade/multi-run-tests"
    / "medium-blackhole-run1.log"
)
if len(sys.argv) > 1:
    LOG = Path(sys.argv[1]).expanduser()
ATTACKER = os.environ.get("VANET_BLACKHOLE_ATTACKER", "5")

NORMAL_COLOR = (0, 180, 0, 255)
ATTACK_COLOR = (255, 0, 0, 255)

# NS3 FLOW ROLE COLORS
SOURCE_COLOR = (40, 110, 255, 255)
DEST_COLOR = (255, 215, 0, 255)

def load_flow_roles():
    sources = set()
    destinations = set()

    pattern = re.compile(
        r"\[BLACKHOLE DROP\].*?"
        r"Node=(\d+).*?"
        r"Source=(\d+\.\d+\.\d+\.\d+).*?"
        r"Destination=(\d+\.\d+\.\d+\.\d+)"
    )

    for line in LOG.read_text().splitlines():
        match = pattern.search(line)

        if not match or match.group(1) != ATTACKER:
            continue

        src_ip = match.group(2)
        dst_ip = match.group(3)

        for ip, target in (
            (src_ip, sources),
            (dst_ip, destinations)
        ):
            parts = ip.split(".")
            if parts[:3] != ["10", "1", "1"]:
                continue

            node = int(parts[3]) - 1

            # Vehicle IDs are 0..79; RSU IDs are 80 and 81.
            if 0 <= node < 80 and str(node) != ATTACKER:
                target.add(str(node))

    return sources, destinations


def load_events():
    events = []

    pattern = re.compile(
        r"\[BLACKHOLE DROP\].*?"
        r"Time=([\d.]+)s\s+Node=(\d+)"
    )

    for line in LOG.read_text().splitlines():
        match = pattern.search(line)

        if match and match.group(2) == ATTACKER:
            events.append(float(match.group(1)))

    return sorted(events)

def main():
    if not CONFIG.exists():
        sys.exit(f"SUMO configuration not found: {CONFIG}")

    if not LOG.exists():
        sys.exit(f"NS-3 log not found: {LOG}")

    events = load_events()
    sources, destinations = load_flow_roles()

    print("Source vehicles:", sorted(sources, key=int))
    print("Destination vehicles:", sorted(destinations, key=int))


    if not events:
        sys.exit(f"No Black Hole events for Vehicle {ATTACKER}")

    print("=== VANET BLACK HOLE VISUALIZATION ===")
    print("Attacker:", ATTACKER)
    print("NS-3 drop events:", len(events))
    print("First drop:", events[0])
    print("Last drop:", events[-1])

    os.chdir(ROOT)

    traci.start([
        "sumo-gui",
        "-c", str(CONFIG),
        "--start"
    ])

    next_event = 0
    tracked = False
    returned_to_map = False
    reported_117 = False
    cumulative_drops = 0
    attack_started = False

    try:
        while (traci.simulation.getMinExpectedNumber() > 0 and traci.simulation.getTime() < 300):
            traci.simulationStep()

            sim_time = traci.simulation.getTime()
            active = set(traci.vehicle.getIDList())

            while (
                next_event < len(events)
                and events[next_event] <= sim_time
            ):
                event_time = events[next_event]
                cumulative_drops += 1
                attack_started = True

                print(
                    f"[BLACKHOLE EVENT] "
                    f"Time={event_time:.4f}s "
                    f"Vehicle={ATTACKER} "
                    f"TotalDrops={cumulative_drops}",
                    flush=True
                )

                next_event += 1

            # Color observed communication roles without modifying mobility.
            for vid in sources & active:
                traci.vehicle.setColor(vid, SOURCE_COLOR)

            for vid in destinations & active:
                traci.vehicle.setColor(vid, DEST_COLOR)

            if ATTACKER in active:
                if attack_started:
                    traci.vehicle.setColor(
                        ATTACKER, ATTACK_COLOR
                    )
                else:
                    traci.vehicle.setColor(
                        ATTACKER, NORMAL_COLOR
                    )

                if not tracked:
                    try:
                        traci.gui.trackVehicle(
                            "View #0", ATTACKER
                        )
                        traci.gui.setZoom(
                            "View #0", 450
                        )
                        tracked = True
                    except traci.TraCIException:
                        pass

            # Restore full-map view when the attacker leaves SUMO.
            if tracked and ATTACKER not in active and not returned_to_map:
                print(
                    f"[CAMERA] Vehicle {ATTACKER} left at {sim_time:.1f}s",
                    flush=True
                )

                traci.gui.trackVehicle("View #0", "")

                (xmin, ymin), (xmax, ymax) = (
                    traci.simulation.getNetBoundary()
                )

                pad = 30.0
                traci.gui.setBoundary(
                    "View #0",
                    xmin - pad, ymin - pad,
                    xmax + pad, ymax + pad
                )

                returned_to_map = True
                print("[CAMERA] Full map restored", flush=True)

            if sim_time >= 117 and not reported_117:
                print(
                    f"[SUMO STATUS] Time={sim_time:.1f}s "
                    f"ActiveVehicles={len(active)} "
                    f"RemainingExpected="
                    f"{traci.simulation.getMinExpectedNumber()}",
                    flush=True
                )
                reported_117 = True

            time.sleep(0.25)

        print()
        print("=== SIMULATION SUMMARY ===")
        print("Black Hole Drops:", cumulative_drops)
        print("Attacker Vehicle:", ATTACKER)
        print("Simulation Time:", traci.simulation.getTime())
        print("Vehicles still active:", traci.vehicle.getIDCount())
        if traci.simulation.getMinExpectedNumber() == 0:
            print("[SUCCESS] All SUMO vehicles completed their trips.")
        else:
            print("[WARNING] Some vehicles remain after 300 seconds.")
            print("Check for congestion or blocked routes.")
        print(
            "Remaining expected vehicles:",
            traci.simulation.getMinExpectedNumber()
        )

        input("Press Enter to close SUMO...")

    finally:
        try:
            traci.close()
        except Exception:
            pass

if __name__ == "__main__":
    main()
