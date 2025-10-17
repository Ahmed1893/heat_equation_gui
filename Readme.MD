# ⚙️🔥 1-D Heat Equation Solver — Interactive GUI

**A sleek Python GUI for solving the 1-D steady-state heat conduction equation**, powered by **C** at its computational core and **CustomTkinter** for modern visuals 🖥️✨  

Whether you're an engineer 🧑‍🔬, student 🎓, or just a curious tinkerer ⚡— this project helps you *visualize* and *understand* heat transfer phenomena like never before.  

---

## 🚀 What’s Inside?

### 🧩 Physics + Programming Combo
This project bridges **numerical heat transfer** and **GUI-based visualization**, featuring:  
- 🧮 Finite Difference Method (FDM) for 1-D steady heat conduction  
- 💡 Gauss Elimination for solving linear systems  
- 🪄 CustomTkinter GUI with smooth dark/light themes  
- 🧰 Automatic compilation & execution of the C solver  

---

## 🧠 Supported Heat Transfer Cases

| Case | Description | Inputs |
|------|--------------|--------|
| 🥇 1 | Fixed Temperatures (Dirichlet BCs) | T₀, Tₗ |
| 🔥 2 | Uniform Heat Generation | T₀, Tₗ, qᵥ, k, L |
| 🧊 3 | Insulated End (Neumann BC) | T₀, Tₗ |
| 🌡️ 4 | Constant Heat Flux | q, Tₗ, k, L |
| 🌬️ 5 | Convection Boundary (Mixed BC) | T∞, Tₗ, L, k, h |

Each case dynamically updates the input fields in the GUI — you only see what you need.  
No more messy forms, just clean engineering elegance 💎  

---

## 🖼️ GUI Preview

✨ A minimal yet powerful interface — enter values, pick your case, and let the solver do the math.  
The output is instantly displayed in the result window.  

*(Insert screenshot below once available)*  
![GUI Preview](preview.png)

---

## 💻 Project Structure

📁 heat_equation_solver/  
│  
├── Solver.c         — ⚙️ C program for the finite difference solver  
├── GUI.py           — 🪟 Python CustomTkinter GUI  
└── README.md        — 📘 You’re reading it right now!  

---

## ⚙️ Installation Guide

### 🐍 Step 1: Install Python
Make sure you have **Python 3.8 or later**.  
Check it with:  
`python --version`

### 🧱 Step 2: Install GCC
You’ll need a C compiler:
- 🪟 Windows: Install MinGW-w64 and add it to PATH.  
- 🍎 macOS: Run `xcode-select --install`.  
- 🐧 Linux: Run `sudo apt install gcc`.

### 🪄 Step 3: Install Python dependencies
Run the following:  
`pip install customtkinter`

(Optional, for future plotting support:)  
`pip install matplotlib`

### 🚀 Step 4: Run the program
In your project folder:  
`python GUI.py`

✅ The GUI automatically compiles `Solver.c` if not already built.  
✅ Choose your case, input your parameters, and hit **Run Solver**.  

---

## 🧮 Example Run

**Case 1: Fixed Temperatures**

| Parameter | Value |
|------------|--------|
| T₀ | 100°C |
| Tₗ | 50°C |
| n | 5 |

**Output:**
```
--- Computed Temperature Distribution ---
T1 = 90.0000 °C
T2 = 80.0000 °C
T3 = 70.0000 °C
T4 = 60.0000 °C
T5 = 50.0000 °C
```

Beautifully simple — and scientifically accurate 🔬🔥  

---

## 🌗 Theme Toggle

Switch instantly between:
- 🌞 Light Mode — bright and clean
- 🌙 Dark Mode — cool and eye-friendly for late-night sessions  

The button updates dynamically and changes its text based on the mode.  

---

## 💡 Why You’ll Love It

- 🎨 Elegant & intuitive interface  
- ⚡ Fast C backend for real-time computation  
- 🧠 Clear structure and modular code  
- 🧰 Easily extendable for transient or 2D cases  
- 🧾 Perfect for students, researchers, and hobbyists  

---

## 💝 Support Me

If you love this project, you can support me to keep creating more awesome open-source tools!  

🌟 **Ways to support:**  
- ⭐ Star the repository on GitHub
- 🐛 Report bugs or request new features  
- 🧑‍🤝‍🧑 Share it with classmates, engineers, and developers  
- 💬 Follow me on GitHub: [github.com/ahmedhamed](https://github.com/ahmedhamed)

Your support keeps this project alive and evolving ❤️  

---

## 🧑‍💻 Author

**Developed by:** [AKY Tricks](https://github.com/Ahmed1893)
Engineer • Maker • Innovator ⚙️💡  

> “Code is where science becomes art.” 🎨  

---

## 🪐 License

MIT License © 2025  AKY Tricks
Feel free to fork, modify, and share — just give credit where it’s due 🌟  

---

## ✨ Final Words

🔥 This isn’t just another solver — it’s a bridge between **engineering principles** and **modern interfaces**.  
📚 Built for **learning, teaching, and creating**.  
💡 Now, you don’t just *compute* heat flow — you *see* it.

---

### ⚙️ _Compute. Visualize. Understand Heat._ 🌡️