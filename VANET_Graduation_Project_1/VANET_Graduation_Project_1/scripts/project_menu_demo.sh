#!/bin/bash

VANET="$HOME/vanet"
NS3="$HOME/ns-3-dev"
RESULTS="$VANET/demo-results"
TESTS="$HOME/vanet-backups/scalability-upgrade/multi-run-tests"

mkdir -p "$RESULTS"

METRICS='Sent Packets:|Received Packets:|PDR:|Packet Loss:|Throughput:|Average End-to-End Delay:'

pause_menu() {
    echo
    read -r -p "Press Enter to return to menu..."
}

show_metrics() {
    local file="$1"

    if [ ! -s "$file" ]; then
        echo "Result file not found: $file"
        return 1
    fi

    grep -E "$METRICS" "$file"
}

run_ns3() {
    local attack="$1"
    local dense="${2:-0}"
    local mode

    if [ "$attack" = "1" ]; then
        mode="blackhole"
    else
        mode="baseline"
    fi

    local logfile="$RESULTS/${mode}.log"

    echo
    echo "=========================================="
    echo "Running NS-3: $mode"
    echo "Vehicles: 80"
    echo "Attacker ID: 5"
    echo "Traffic Scale: 1.0"
    echo "Dense Traffic: $dense"
    echo "Run ID: 1"
    echo "=========================================="

    if (
        cd "$NS3" &&
        ./ns3 run "scratch/vanet-blackhole-detection --enableBlackhole=$attack --attackerId=5 --trafficScale=1.0 --enableDenseTraffic=$dense --runId=1"
    ) > "$logfile" 2>&1; then

        echo
        echo "[SUCCESS] NS-3 simulation completed."
        show_metrics "$logfile"

        echo
        echo "Black Hole Drops:"
        grep -c '\[BLACKHOLE DROP\]' "$logfile"

        echo "Log saved: $logfile"
    else
        echo "[ERROR] NS-3 simulation failed."
        tail -n 25 "$logfile"
        return 1
    fi
}

detect_log() {
    local logfile="$1"
    local mode="${2:-standard}"

    if [ ! -s "$logfile" ]; then
        echo "[ERROR] Missing log: $logfile"
        return 1
    fi

    if [ "$mode" = "windows" ]; then
        python3 "$VANET/detect_blackhole.py" "$logfile" --windows
    else
        python3 "$VANET/detect_blackhole.py" "$logfile"
    fi
}

compare_results() {
    if [ ! -s "$RESULTS/baseline.log" ] ||
       [ ! -s "$RESULTS/blackhole.log" ]; then
        echo "Run options 2 and 3 first."
        return 1
    fi

    echo "===== BASELINE ====="
    show_metrics "$RESULTS/baseline.log"

    echo
    echo "===== BLACK HOLE ====="
    show_metrics "$RESULTS/blackhole.log"
}

show_experiments() {
    if [ ! -d "$TESTS" ]; then
        echo "60-experiment results folder is missing."
        return 1
    fi

    TESTS_DIR="$TESTS" python3 - <<'PY'
from pathlib import Path
from statistics import mean
import os
import re
import subprocess
import sys

folder = Path(os.environ["TESTS_DIR"])
detector = Path.home() / "vanet/detect_blackhole.py"

print()
print("===== 60 EXPERIMENTS SUMMARY =====")
print("10 runs per load and attack condition")
print()
print(f"{'Load':<9} {'Mode':<11} {'Runs':>5} "
      f"{'PDR%':>9} {'Kbps':>9} {'Delay ms':>10} "
      f"{'V5 detected':>12}")

for level in ("low", "medium", "high"):
    for mode in ("baseline", "blackhole"):
        pdrs, rates, delays = [], [], []
        detections = 0

        for run in range(1, 11):
            log = folder / f"{level}-{mode}-run{run}.log"

            if not log.is_file():
                continue

            content = log.read_text()

            def metric(name):
                match = re.search(
                    rf"^{re.escape(name)}:\s*([0-9.]+)",
                    content,
                    re.MULTILINE
                )
                return float(match.group(1)) if match else None

            pdr = metric("PDR")
            rate = metric("Throughput")
            delay = metric("Average End-to-End Delay")

            if None in (pdr, rate, delay):
                continue

            pdrs.append(pdr)
            rates.append(rate)
            delays.append(delay)

            result = subprocess.run(
                [sys.executable, str(detector), str(log)],
                capture_output=True,
                text=True
            )

            if result.returncode == 0 and re.search(
                r"^Node=5 .*Status=SUSPECTED$",
                result.stdout,
                re.MULTILINE
            ):
                detections += 1

        if pdrs:
            print(
                f"{level:<9} {mode:<11} {len(pdrs):>5} "
                f"{mean(pdrs):>9.4f} "
                f"{mean(rates):>9.4f} "
                f"{mean(delays):>10.4f} "
                f"{detections:>8}/{len(pdrs)}"
            )
        else:
            print(f"{level:<9} {mode:<11} NO VALID RESULTS")

print()
print("Detection counts are per run, not overall accuracy.")
PY
}

run_legacy_ns3() {
    (
        cd "$NS3" &&
        ./ns3 run scratch/vanet-spoofing
    )
}

run_legacy_sumo() {
    (
        cd "$VANET" &&
        python3 color_attack.py
    )
}

while true; do
    clear

    echo "======================================================"
    echo "              VANET PROJECT - DOCTOR DEMO"
    echo "======================================================"
    echo " 1) Project Information"
    echo " 2) Run NS-3 Baseline - 80 Vehicles"
    echo " 3) Run NS-3 Black Hole - Vehicle 5"
    echo " 4) Run Black Hole Detection"
    echo " 5) Compare PDR / Throughput / Delay"
    echo " 6) Run SUMO GUI - 80 Vehicles"
    echo " 7) Run SUMO Black Hole Visualization"
    echo " 8) Run Full Demo - NS-3 + SUMO"
    echo " 9) Show 60 Experiments Summary"
    echo "------------------------------------------------------"
    echo "10) Legacy ID Spoofing - NS-3"
    echo "11) Legacy ID Spoofing - SUMO"
    echo "12) Legacy ID Spoofing - Full Demo"
    echo "------------------------------------------------------"
    echo " 0) Exit"
    echo "======================================================"

    read -r -p "Choose an option [0-12]: " choice || break

    clear

    case "$choice" in
        1)
            echo "===== VANET PROJECT INFORMATION ====="
            echo "Vehicles: 80"
            echo "RSUs: 2"
            echo "Routing: AODV"
            echo "Simulation: ns-3 + SUMO"
            echo "Attack: Black Hole transit packet dropping"
            echo "Attacker: Vehicle 5"
            echo "Detection: Offline RX/FORWARD behavior analysis"
            echo "SUMO visualization: replay of NS-3 log events"
            echo "Traffic: Low / Medium / High tested"
            echo "Experiments: 60 completed"
            ;;

        2)
            run_ns3 0
            ;;

        3)
            run_ns3 1
            ;;

        4)
            echo "===== BASELINE DETECTION ====="
            detect_log "$RESULTS/baseline.log"

            echo
            echo "===== BLACK HOLE DETECTION ====="
            detect_log "$RESULTS/blackhole.log"
            ;;

        5)
            compare_results
            ;;

        6)
            echo "Opening SUMO GUI..."
            (
                cd "$VANET" &&
                sumo-gui -c sim.sumocfg --start --delay 100
            )
            ;;

        7)
            echo "Opening SUMO Black Hole visualization..."
            (
                cd "$VANET" &&
                python3 color_blackhole.py
            )
            ;;


        8)
            echo "===== FULL VANET DEMO - AI BLACK HOLE ====="
            echo "Vehicles: 80 | RSUs: 2 | AODV"
            echo "Black Hole Attacker: Vehicle 20"
            echo "Attacker IP: 10.1.1.21"
            echo "Run ID: 1"
            echo

            off_log="$RESULTS/ai-blackhole-off.log"
            on_log="$RESULTS/ai-blackhole-on.log"

            echo "===== STEP 1: BLACK HOLE WITHOUT MITIGATION ====="

            if (
                cd "$NS3" &&
                ./ns3 run "vanet-blackhole-ai-test --enableBlackhole=1 --attackerId=20 --enableMitigation=0 --disableAttackerAiReports=1 --independentAiMitigation=1 --reliableAlerts=1 --runId=1"
            ) > "$off_log" 2>&1; then

                echo "[SUCCESS] Black Hole baseline completed."
            else
                echo "[ERROR] Baseline simulation failed."
                tail -n 25 "$off_log"
                pause_menu
                continue
            fi

            echo
            echo "===== STEP 2: BLACK HOLE WITH AI MITIGATION ====="

            if (
                cd "$NS3" &&
                ./ns3 run "vanet-blackhole-ai-test --enableBlackhole=1 --attackerId=20 --enableMitigation=1 --disableAttackerAiReports=1 --independentAiMitigation=1 --reliableAlerts=1 --runId=1"
            ) > "$on_log" 2>&1; then

                echo "[SUCCESS] AI mitigation simulation completed."
            else
                echo "[ERROR] AI mitigation simulation failed."
                tail -n 25 "$on_log"
                pause_menu
                continue
            fi

            echo
            echo "===== STEP 3: MALICIOUS AODV RREP ====="
            grep -m 5 '\[MALICIOUS RREP\]' "$off_log" || true

            echo
            echo "===== STEP 4: BLACK HOLE PACKET DROPS ====="
            grep -m 5 '\[BLACKHOLE DROP\]' "$off_log" || true

            echo
            echo "===== STEP 5: INDEPENDENT RANDOM FOREST DETECTION ====="
            grep -m 8 '\[AI INDEPENDENT DECISION\]' "$on_log" || true

            echo
            echo "===== STEP 6: AI MITIGATION ====="
            grep -m 5 '\[AI INDEPENDENT MITIGATION\]' "$on_log" || true

            echo
            echo "===== STEP 7: ACK AND SELECTIVE RETRANSMISSION ====="
            grep -m 6 '\[AI SELECTIVE ROUND\]' "$on_log" || true

            echo
            echo "===== STEP 8: NETWORK PERFORMANCE ====="

            echo "--- BLACK HOLE WITHOUT MITIGATION ---"
            show_metrics "$off_log"

            echo
            echo "--- BLACK HOLE WITH AI MITIGATION ---"
            show_metrics "$on_log"

            echo
            echo "===== BLACK HOLE DROP COMPARISON ====="
            echo "Without mitigation: $(grep -c '\[BLACKHOLE DROP\]' "$off_log")"
            echo "With mitigation:    $(grep -c '\[BLACKHOLE DROP\]' "$on_log")"

            echo
            echo "===== SAVED LOGS ====="
            echo "$off_log"
            echo "$on_log"

            echo
            echo "===== STEP 9: SUMO VISUALIZATION ====="
            echo "Attacker Vehicle 20 = RED after attack starts"
            echo "Sources = BLUE"
            echo "Destinations = YELLOW"
            echo "Normal attacker before attack = GREEN"
            echo
            echo "Opening SUMO replay from the no-mitigation log."

            (
                cd "$VANET" &&
                VANET_BLACKHOLE_ATTACKER=20 \
                    python3 color_blackhole.py "$off_log"
            )

            echo
            echo "===== FULL AI BLACK HOLE DEMO FINISHED ====="
            ;;

        9)
            show_experiments
            ;;

        10)
            run_legacy_ns3
            ;;

        11)
            run_legacy_sumo
            ;;

        12)
            if run_legacy_ns3; then
                run_legacy_sumo
            fi
            ;;

        0)
            echo "Exiting VANET menu..."
            break
            ;;

        *)
            echo "Invalid option."
            ;;
    esac

    pause_menu
done
