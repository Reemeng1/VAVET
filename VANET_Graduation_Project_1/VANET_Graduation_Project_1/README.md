# VANET Graduation Project 1

## Project Overview
Simulation of AODV Black Hole attacks in VANETs,
with Random Forest detection and AI-based mitigation.

## Main Components
- ns-3 network simulation and AODV modifications
- Malicious RREP route attraction and packet dropping
- Random Forest behavioral detection
- Next-hop blocking and reliable security alerts
- SUMO visualization of recorded attack events
- Experimental logs and performance comparison

## Environment
Ubuntu 22.04.4 LTS
ns-3 development revision: ns-3.47-81-g698c627c3
SUMO 1.12.0
Python 3.10.12

## Installation Notes
This package contains project-specific source files.
It does not include the full ns-3 installation.

Copy the ns3/ files into the matching paths of a
compatible ns-3 source tree before building.

The SUMO configuration refers to map.net.xml and
trips.trips.xml in the same directory.

The original menu expects the user's established
~/vanet and ~/ns-3-dev project environment.
Additional local dependencies may be needed.

## Main Demo
cd ~/vanet
bash project_menu_demo.sh

Choose option 8 (Full Demo).

## Important
The SUMO attack visualization replays recorded ns-3
events; it is not live bidirectional coupling.
