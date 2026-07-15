# AI-Powered CFOP Rubik's Cube Solver

An end-to-end Artificial Intelligence system that scans a physical Rubik's Cube via webcam and calculates the optimal CFOP (Cross, F2L, OLL, PLL) solution in milliseconds. 

This project bridges **Computer Vision (Python/OpenCV)** with a custom **High-Performance State-Space Search Engine (C++)**, culminating in an automated 3D web animation of the solution.

---

## Features
* **Computer Vision Scanner:** Uses OpenCV and HSV color-space mapping to accurately read physical cube states under variable lighting conditions.
* **Microservice Architecture:** Python handles the UI and Vision, mathematically validates the state using Kociemba's algorithm, and passes the parsed data to the C++ engine.
* **Lightning-Fast C++ Backend:** Navigates the Rubik's Cube's $4.3 \times 10^{19}$ state space in `< 2.0 seconds` using advanced pathfinding algorithms.
* **Live 3D Animation:** Automatically generates URL-encoded REST API links to seamlessly playback the calculated solution in a 3D web browser (`alg.cubing.net`).
* **Human-In-The-Loop (HITL):** Fallback CLI mode allowing users to manually edit or input cube states if hardware/lighting fails.

---

## Advanced Computer Science Concepts Applied

This engine was built to overcome the classic memory constraints of complex combinatorial puzzles. 

* **64-Bit Bitboard Representation:** Instead of using arrays or strings, the cube's state is compressed into two `uint64_t` integers (Corners and Edges). Move generation is executed purely through bitwise operations and masking, dropping memory usage from hundreds of bytes per node to just 16 bytes.
* **State-Masked Breadth-First Search (BFS):** Used to solve the Cross. By masking irrelevant pieces and hashing only the 4 cross edges into a 20-bit integer, the BFS can search depths of up to 10 moves instantly while capping RAM usage at exactly 1 Megabyte, completely avoiding the $O(b^d)$ memory explosion.
* **Iterative Deepening Depth-First Search (IDDFS):** Used to solve F2L (First Two Layers). Standard BFS crashes at depth 11 due to exponential memory allocation (`std::bad_alloc`). IDDFS guarantees the shortest path to solve complex F2L pairs using only $O(d)$ memory (0 MB RAM footprint).
* **Heuristic Move Pruning:** Eliminates redundant branches (e.g., `U` followed by `U'`, or identical face turns) and strictly orders commutative moves (e.g., `U` then `D`), reducing the search branching factor from 18 to ~11.
* **$O(1)$ Hash Map Parsing:** The Final Layer (OLL and PLL) abandons tree-search entirely, utilizing a pre-computed Axis-Tracking parser and an `unordered_map` dictionary to recognize pattern signatures in constant time.

---

## Tech Stack
* **Backend Engine:** C++17
* **Vision & Middleware:** Python 3.x
* **Libraries:** OpenCV (`cv2`), `numpy`, `kociemba`, `subprocess`
* **Visualization:** URL encoding to Web/Three.js (alg.cubing.net)

---

## Installation & Setup

### 1. Clone the Repository
```bash
git clone https://github.com/Rahul-Sai-Indeevar/Rubiks-Cube-Solver.git
cd Rubiks-Cube-Solver
```

### 2. Compile the C++ Engine
You must compile the C++ code with the `-O3` flag for maximum compiler optimization. This makes the search engine up to 50x faster.
* **Windows (MinGW/GCC):**
  ```bash
  g++ -O3 main.cpp -o solver.exe
  ```
* **Mac/Linux:**
  ```bash
  g++ -O3 main.cpp -o solver
  ```

### 3. Install Python Dependencies
```bash
pip install opencv-python numpy kociemba
```

---

## Usage

### Option A: Webcam Vision Scanner (Full Experience)
Run the OpenCV script to scan a physical cube.
```bash
python vision.py
```
1. Hold your Rubik's cube up to the webcam.
2. Follow the on-screen **Yellow text instructions** carefully to ensure the correct orientation (e.g., "Make sure BLUE is pointing UP").
3. Press `SPACE` to capture each face.
4. Verify the string in the terminal, press `ENTER`, and watch the 3D animation pop up!

### Option B: Manual Input (CLI Mode)
If you don't have a webcam or the lighting is poor, use the CLI fallback tool.
```bash
python manual.py
```
1. Follow the ASCII map printed in the terminal.
2. Type the 54-character string of your scrambled cube.
3. The C++ engine will instantly solve it and launch the 3D visualizer.

---

## Project Structure
```text
├── main.cpp          # The core C++ state-space search engine
├── vision.py         # Python OpenCV script for webcam color extraction
├── manual.py         # Fallback Python CLI for manual state input
└── README.md         # Project documentation
```

---

## Future Improvements to make
* **Thistlethwaite/Kociemba Integration:** Upgrade the backend to optionally bypass CFOP entirely and calculate absolute mathematically optimal solves (God's Algorithm < 20 moves).
* **Color Calibration:** Implement dynamic K-Means clustering in Python to automatically adjust HSV thresholds based on the room's ambient lighting.
* **Full-Stack UI:** Wrap the Python scripts into a FastAPI backend and build a React frontend to host the tool purely on the web.
