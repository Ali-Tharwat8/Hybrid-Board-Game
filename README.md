# 🎲 Hybrid Board Game – Snake & Ladders + Cards

Welcome to the **Hybrid Board Game**, a modern take on the classic *Snakes & Ladders* with an exciting twist: **special action cards** and a **design mode** to create your own boards.  
This project is built in **C++** and features a clean modular architecture and interactive gameplay.

---

## 🚀 Features

- 🐍 Classic **Snakes & Ladders** mechanics  
- 🃏 **13 special action cards** that affect gameplay (skip, move extra, swap, etc.)  
- 🎨 **Design Mode** – add/remove snakes, ladders, and cards, then save your board  
- 💾 Save/Load system for games and board designs  
- 👥 Support for multiple players  
- 🖼️ Simple GUI with token movement and board visualization  

---

## 📸 Demo

*(Screenshots will appear here if available – run the game to see it in action!)*  

---

## 🛠️ Project Structure

- **ApplicationManager** → Controls the entire game flow  
- **Grid & Cell** → Board structure, snakes & ladders placement  
- **GameObject** → Base class for all board elements (snakes, ladders, cards)  
- **Cards (CardOne → CardThirteen)** → Each card defines a unique action  
- **Player** → Tracks player state (position, turn, moves)  
- **Actions** → Executing moves, drawing cards, saving, and loading  
- **Input / Output** → Manages user interaction and drawing  

A full class diagram (`ClassDiagram.cd`) is included in the repository.

---

## 📦 Requirements

- C++11 or later  
- Visual Studio (recommended, project includes `.sln` and `.vcxproj`)  
- CMUgraphics library (included in the project folder)  

---

## 🏗️ Installation & Build

1. Clone this repository:

   ```bash
   git clone https://github.com/Ali-Tharwat8/Hybrid-Board-Game.git
   cd Hybrid-Board-Game
