# Mars Factory Simulator — C++20 OOP Console Application

[![Language: C++20](https://img.shields.io/badge/Language-C%2B%2B20-00599C.svg?logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![Build: CMake](https://img.shields.io/badge/Build-CMake-064F8C.svg?logo=cmake&logoColor=white)](https://cmake.org/)
[![Course: POO](https://img.shields.io/badge/Course-Object--Oriented_Programming-blue.svg)](https://www.isec.pt)
[![Institution: ISEC](https://img.shields.io/badge/Institution-ISEC_Coimbra-red.svg)](https://www.isec.pt)

> [!NOTE]  
> **Academic Context:**  
> Developed for the **Object-Oriented Programming (Programação Orientada a Objetos - POO)** curricular unit in the **BSc in Computer Engineering (LEI)** at **ISEC - Instituto Superior de Engenharia de Coimbra** (Academic Year 2026/2027).

---

## 📌 Project Overview

A console-based simulator of an industrial factory on Mars implemented in **C++20**. Players manage credits, build and orient production chains across a 2D Martian terrain grid (up to 26×26), hire and assign engineers to accelerate production cycles, and launch extracted raw materials or refined products back to Earth.

All simulation parameters (grid limits, machine costs, durations, loss probabilities, crafting recipes, and item values) are centralized in [`Settings.h`](./Settings.h).

---

## 🏗️ Architecture & OOP Highlights

The project focuses on core C++ Object-Oriented Programming principles and explicit manual memory management (without smart pointers):

* **Screen & Grid Rendering (`Ecra`, `Posicao`):**
  * Fixed-size `char[40][80]` screen buffer (strictly without STL containers) supporting borders, bounds-safe clipping, coordinate rulers (`A..Z`), and single-pass console rendering.
  * Terrain cells representing soil, craters, and exhaustible mineral deposits (iron, silicon, ice) that revert to soil once depleted.
* **Polymorphic Item Hierarchy (`Item`, `MateriaPrima`, `ProdutoRefinado`):**
  * Supports 7 item types: iron ore (`f`), raw silicon (`s`), ice (`g`), iron plates (`p`), pure silicon (`i`), water (`a`), and habitat kits (`k`).
  * Uses polymorphic `transforma()` for refining raw materials and `operator==` for recipe matching.
* **Polymorphic Machine Hierarchy (`Maquina` + 6 Subclasses):**
  * **`Perfuradora` (Drill):** Extracts raw resources from deposits with upgradeable loss probability.
  * **`Transportador` (Conveyor):** Moves items cell-by-cell according to output orientation.
  * **`Refinaria` (Refinery):** Converts raw materials into refined components.
  * **`Oficina` (Workshop):** Crafts Habitat Kits (`2× iron plates + 1× pure silicon + 1× water`), supporting duration upgrades.
  * **`Silo`:** FIFO storage implemented with a custom dynamic `Item**` array (no STL containers) and upgradeable loss rate.
  * **`Lancador` (Launcher):** Dispatches items to Earth for credits with recharge period and upgradeable reliability.
  * Deep cloning via virtual `duplica()` and full Rule of Three (`copy constructor`, `operator=`, `~destructor`) across every subclass.
* **Engineer Management (`Engenheiro`):**
  * Auto-incremented IDs, assignment to machines to reduce processing duration (down to 1 tick minimum), automatic release when a machine is sold, per-tick salaries, and automatic departure if factory credits reach `<= 0`.
* **Command Pattern & In-Memory Snapshots (`Simulador`, `Comando`):**
  * Polymorphic hierarchy of **17 commands** with syntax validation and built-in help (`ajuda` / `ajuda <comando>`).
  * Unified `std::istream&` command loop handling both interactive keyboard sessions and scripted batch files (`executa`).
  * Full deep-copy factory snapshots stored in memory (`grava` / `recupera`) via `Fabrica`'s copy constructor and assignment operator.

---

## ⌨️ Command Reference

| Category | Commands |
| :--- | :--- |
| **Factory & Simulation** | `fabrica`, `carrega`, `avanca`, `estado`, `lposicao` |
| **Machines** | `compra`, `vende`, `roda`, `melhora` |
| **Engineers** | `contrata`, `atribui`, `despede` |
| **Snapshots & System** | `grava`, `recupera`, `executa`, `ajuda`, `fim` |

Run `ajuda` inside the simulator for syntax summaries, or `ajuda <comando>` for detailed usage instructions.

---

## 📁 Repository Structure

```text
├── main.cpp                      # Program entry point
├── Settings.h                    # Centralized simulation constants
├── Ecra.h / Ecra.cpp             # 40x80 console buffer renderer
├── posicao.h / posicao.cpp       # Terrain grid cells and deposits
├── item.h / item.cpp             # Item, MateriaPrima, and ProdutoRefinado classes
├── maquina.h / maquina.cpp       # Base Maquina class and all 6 machine subclasses
├── engenheiro.h / engenheiro.cpp # Engineer entity and machine assignment
├── fabrica.h / fabrica.cpp       # Factory grid, economy, tick loop, and deep copy
├── simulador.h / simulador.cpp   # Interactive/batch loop and snapshot manager
├── comando.h / comando.cpp       # Abstract Comando base class
├── comandos_*.h / comandos_*.cpp # 17 concrete command implementations
├── mapa1.txt                     # Sample 6x10 terrain map file for `carrega`
├── CMakeLists.txt                # CMake project configuration (C++20)
├── RelatorioFinal.pdf            # 11-page technical report and testing summary
└── README.md                     # Project documentation
```

---

## 🚀 Building and Running

### Option 1: Using CMake / CLion
Open the folder in **CLion**, or build from the terminal:
```bash
git clone https://github.com/rodrigoideia19/cpp-mars-factory-simulator.git
cd cpp-mars-factory-simulator
cmake -B build
cmake --build build
./build/TrabalhoPraticoPOO2627
```

### Option 2: Direct Compilation with `g++`
```bash
g++ -std=c++20 -Wall -Wextra *.cpp -o mars_factory
./mars_factory
```

> **Tip:** Inside the simulator, try `carrega mapa1.txt` to load the included sample map, or `fabrica 10 15` to generate a random terrain.

---

## 📄 Technical Report

Full class diagrams, architectural decisions, memory management analysis, and test cases are documented in [`RelatorioFinal.pdf`](./RelatorioFinal.pdf).

---

## 👥 Authors

* **Rodrigo Salgueiro da Silva Ideia** — Student ID: `2024140892` ([GitHub](https://github.com/rodrigoideia19))
* **Miguel Calçada do Rosário** — Student ID: `2024140881`

*Equal contribution (50% / 50%) — BSc in Computer Engineering (LEI), Instituto Superior de Engenharia de Coimbra (ISEC)*
