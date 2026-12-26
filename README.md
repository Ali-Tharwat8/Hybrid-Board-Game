<div align="center">

<img src="./assets/banner.svg" width="100%" alt="HYBRID BOARD GAME"/>

<a href="https://github.com/Ali-Tharwat8/Hybrid-Board-Game">
<img src="https://readme-typing-svg.demolab.com?font=JetBrains+Mono&weight=600&size=20&pause=1100&color=F59E0B&center=true&vCenter=true&width=880&height=36&lines=C%2B%2B+Object-Oriented+Design+%7C+99-Cell+GUI+Grid+(CMUgraphicsLib);13+Unique+Action+%26+Monopoly+Station+Cards+(CardOne+to+CardThirteen);Full+Board+Design+Mode%2C+Clipboard+Copy%2FCut%2FPaste+%26+File+Save%2FLoad" alt="Typing animation"/>
</a>

<br/>

<img src="https://img.shields.io/badge/Language-C%2B%2B%20OOD-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++"/>
<img src="https://img.shields.io/badge/Graphics-CMUgraphicsLib-818CF8?style=for-the-badge" alt="GUI"/>
<img src="https://img.shields.io/badge/Patterns-Command%20%7C%20Polymorphism-34D399?style=for-the-badge" alt="Patterns"/>
<img src="https://img.shields.io/badge/Course-CMPG102%20Programming-38BDF8?style=for-the-badge" alt="CMPG102"/>

<br/>

<table align="center">
<tr>
<td align="center"><h2>99</h2><sub>Numbered Grid<br/>Board Cells (9×11)</sub></td>
<td align="center"><h2>13</h2><sub>Polymorphic<br/>Action Cards</sub></td>
<td align="center"><h2>2 Modes</h2><sub>Board Design Mode<br/>&amp; 4-Player Play Mode</sub></td>
<td align="center"><h2>I/O</h2><sub>Persistent Save<br/>&amp; Load Serialization</sub></td>
<td align="center"><h2>3</h2><sub>Engineers<br/>Cairo University</sub></td>
</tr>
</table>

<br/>

**[Overview](#overview) · [Architecture](#architecture) · [13 Action Cards](#cards) · [Design & Play Modes](#modes) · [Quick Start](#quickstart) · [Repository Structure](#structure) · [Team](#team)**

<br/>

<img src="./assets/board-game-sim.svg" width="100%" alt="Hybrid Board Game Snakes Ladders and Monopoly Action Cards Animation"/>

</div>

---

<a id="overview"></a>
## Overview

**Hybrid Board Game** fuses classic **Snakes & Ladders** with **Monopoly property ownership & action cards** into a desktop GUI game engineered in **C++** using **Object-Oriented Design** and `CMUgraphicsLib`. Players can switch seamlessly between a full **Board Design Mode** (placing snakes, ladders, and parameterized cards, copying/cutting/pasting/editing cards, and saving/loading custom boards to disk) and a **4-Player Play Mode** featuring wallets, rent fees, teleports, extra rolls, and deterministic/random dice input.

---

<a id="architecture"></a>
## Object-Oriented Architecture

```mermaid
flowchart TB
    APP["ApplicationManager<br/>Main Event Loop &amp; Command Dispatcher"] -->|"Creates"| ACT["Action Hierarchy (Command Pattern)<br/>AddLadder · AddSnake · AddCard · Delete<br/>Copy/Cut/Paste/Edit · Save · Load · RollDice"]
    APP --> GRID["Grid (9×11 Cells)<br/>Board State, Players &amp; Clipboard"]
    GRID --> IO["Input &amp; Output (CMUgraphicsLib)<br/>Toolbar, Grid Render &amp; Status Bar"]
    GRID --> OBJ["GameObject (Abstract Base)"]
    OBJ --> LAD["Ladder"]
    OBJ --> SNK["Snake"]
    OBJ --> CRD["Card (CardOne → CardThirteen)<br/>Polymorphic Apply() · Save() · Load()"]

    style APP fill:#111B33,stroke:#38BDF8,color:#FFFFFF
    style CRD fill:#1E1B4B,stroke:#818CF8,color:#FFFFFF
    style GRID fill:#0D1117,stroke:#34D399,color:#E2E8F0
```

---

<a id="cards"></a>
## Complete 13-Card Deck (`CardOne` – `CardThirteen`)

| Card | Class | Gameplay Effect (`Apply`) |
| :---: | :--- | :--- |
| **1** | `CardOne` | Decrements landing player's wallet by a configurable integer amount |
| **2** | `CardTwo` | Increments landing player's wallet by a configurable integer amount |
| **3** | `CardThree` | Moves player forward to the start of the next `Ladder` ahead (and climbs it) |
| **4** | `CardFour` | Moves player forward to the head of the next `Snake` ahead (and slides down) |
| **5** | `CardFive` | Moves player forward again by the same number just rolled on the dice |
| **6** | `CardSix` | Moves player backward by the same number just rolled on the dice |
| **7** | `CardSeven` | Grants the player an immediate extra dice roll (`SetExtraTurn(true)`) |
| **8** | `CardEight` | Prevents the player from rolling on their next turn (`SetSkipTurn(true)`) |
| **9** | `CardNine` | Teleports player directly to a designer-configured target cell (`1..99`) |
| **10–13** | `CardTen` – `CardThirteen` | **Monopoly Stations** — shared static `cardPrice`, `fees`, and `owner` pointer; first buyer claims all cells of that card type and collects rent from opponents |

---

<a id="modes"></a>
## Supported Actions & GUI Toolbar (`DEFS.h` · `images/`)

<div align="center">
<table>
<tr>
<td align="center"><img src="./images/Menu_Ladder.jpg" width="44" alt="Add Ladder"/><br/><sub>Add Ladder</sub></td>
<td align="center"><img src="./images/Menu_Snake.jpg" width="44" alt="Add Snake"/><br/><sub>Add Snake</sub></td>
<td align="center"><img src="./images/Menu_Card.jpg" width="44" alt="Add Card"/><br/><sub>Add Card</sub></td>
<td align="center"><img src="./images/Edit.jpg" width="44" alt="Edit Card"/><br/><sub>Edit Card</sub></td>
<td align="center"><img src="./images/Copy.jpg" width="44" alt="Copy"/><br/><sub>Copy</sub></td>
<td align="center"><img src="./images/Cut.jpg" width="44" alt="Cut"/><br/><sub>Cut</sub></td>
<td align="center"><img src="./images/Paste.jpg" width="44" alt="Paste"/><br/><sub>Paste</sub></td>
<td align="center"><img src="./images/Save.jpg" width="44" alt="Save Grid"/><br/><sub>Save</sub></td>
<td align="center"><img src="./images/open.jpg" width="44" alt="Open Grid"/><br/><sub>Load</sub></td>
<td align="center"><img src="./images/Menu_Dice.jpg" width="44" alt="Roll Dice"/><br/><sub>Roll Dice</sub></td>
</tr>
</table>
</div>

- **Design Mode:** `ADD_LADDER`, `ADD_SNAKE`, `ADD_CARD`, `DELETE_OBJECT`, `COPY_CARD`, `CUT_CARD`, `PASTE_CARD`, `EDIT_CARD`, `SAVE_GRID`, `OPEN_GRID`, `TO_PLAY_MODE`, `EXIT`.
- **Play Mode:** `ROLL_DICE` (random 1–6), `INPUT_DICE` (manual test dice value), `NEW_GAME` (resets 4 players, wallets, and station owners), `TO_DESIGN_MODE`.

---

<a id="quickstart"></a>
## Quick Start (Visual Studio)

1. Open [`PT-Project.vcxproj`](./PT-Project.vcxproj) in **Visual Studio** (Windows, C++ desktop workload; `CMUgraphicsLib` is bundled in the repository).
2. Build and run (`F5` / `Ctrl+F5`).
3. Use the top toolbar in **Design Mode** to construct a board (or click **Open Grid** to load [`SaveGrid`](./SaveGrid)), then click **Switch to Play Mode** to start rolling!

---

<a id="structure"></a>
## Repository Structure

```text
Hybrid-Board-Game/
├── ApplicationManager.h / .cpp     # Action factory & main UI loop
├── Grid.h / .cpp & Cell.h / .cpp   # 99-cell board matrix & player turn manager
├── Player.h / .cpp                 # Wallet, turn count, dice history & movement
├── GameObject.h / Ladder / Snake   # Polymorphic board objects
├── Card.h & CardOne..CardThirteen  # 13 parameterized action & Monopoly station cards
├── *Action.h / .cpp                # Command classes (Add, Delete, Copy/Cut/Paste, Save/Load, Dice)
├── Input.h/.cpp & Output.h/.cpp    # CMUgraphicsLib rendering & toolbar interaction
├── CMUgraphicsLib/                 # Bundled C++ graphics library
└── assets/                         # Animated board & action card simulation SVG
```

---

<a id="team"></a>
## Team

<div align="center">
<table>
<tr>
<td align="center"><a href="https://github.com/Ali-Tharwat8"><img src="https://github.com/Ali-Tharwat8.png?size=96" width="64" height="64" alt="Ali Tharwat"/><br/><sub><b>Ali Tharwat</b></sub></a><br/><sub><code>@Ali-Tharwat8</code></sub></td>
<td align="center"><a href="https://github.com/HabibaMahmoud2005"><img src="https://github.com/HabibaMahmoud2005.png?size=96" width="64" height="64" alt="Habiba Mahmoud"/><br/><sub><b>Habiba Mahmoud</b></sub></a><br/><sub><code>@HabibaMahmoud2005</code></sub></td>
<td align="center"><a href="https://github.com/AhmedMaged239"><img src="https://github.com/AhmedMaged239.png?size=96" width="64" height="64" alt="Ahmed Maged"/><br/><sub><b>Ahmed Maged</b></sub></a><br/><sub><code>@AhmedMaged239</code></sub></td>
</tr>
</table>
</div>

---

<div align="center">
<sub>CMPG102 Programming Techniques · Faculty of Engineering, Cairo University</sub>
</div>
