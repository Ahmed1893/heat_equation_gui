import customtkinter as ctk
import subprocess
import os
import matplotlib.pyplot as plt
from io import StringIO

# ==============================
# GLOBAL SETTINGS
# ==============================
ctk.set_default_color_theme("blue")
ctk.set_appearance_mode("dark")

# ==============================
# Helper: Integer validation
# ==============================
def only_digits(new_val):
    if new_val == "":
        return True
    return new_val.isdigit()

# ==============================
# Run Solver.c with argv
# ==============================
def run_solver():
    try:
        case = case_var.get()
        n_text = points_entry.get().strip()
        if not n_text.isdigit():
            show_output("⚠️ Please enter a valid integer for number of points.")
            return

        n = int(n_text)
        if n < 2:
            show_output("❌ Number of points must be >= 2.")
            return

        # Collect parameters for each case
        params = [str(case)]
        if case == 1:
            params += [T0_var.get(), Tl_var.get()]
        elif case == 2:
            params += [T0_var.get(), Tl_var.get(), qv_var.get(), K_var.get(), L_var.get()]
        elif case == 3:
            params += [T0_var.get(), Tl_var.get()]
        elif case == 4:
            params += [q_var.get(), Tl_var.get(), K_var.get(), L_var.get()]
        elif case == 5:
            params += [Tinf_var.get(), Tl_var.get(), L_var.get(), K_var.get(), h_var.get()]

        params = [p if p.strip() != "" else "0" for p in params]
        params.append(str(n))

        exe_name = "Solver.exe" if os.name == "nt" else "Solver"
        if not os.path.exists(exe_name):
            if os.path.exists("Solver.c"):
                compile_proc = subprocess.run(["gcc", "Solver.c", "-o", exe_name],
                                              capture_output=True, text=True)
                if compile_proc.returncode != 0:
                    show_output("❌ Compilation failed:\n" + compile_proc.stderr)
                    return
            else:
                show_output("❌ Missing Solver.c file.")
                return

        # Run executable with argv
        cmd = ["./" + exe_name] + params
        result = subprocess.run(cmd, capture_output=True, text=True)
        output = result.stdout + result.stderr
        show_output(output)

        # Try to parse numeric output for plotting
        plot_from_output(output)

    except Exception as e:
        show_output(f"❌ Error: {e}")

# ==============================
# Plotting helper
# ==============================
def plot_from_output(text):
    lines = text.strip().splitlines()
    data = []
    for line in lines:
        parts = line.strip().split()
        if len(parts) == 2:
            try:
                x = float(parts[0])
                y = float(parts[1])
                data.append((x, y))
            except ValueError:
                continue

    if len(data) >= 2:
        x_vals, y_vals = zip(*data)
        plt.figure("Temperature Distribution", figsize=(6, 4))
        plt.plot(x_vals, y_vals, "o-", linewidth=2)
        plt.title("Temperature Distribution")
        plt.xlabel("Position (Index)")
        plt.ylabel("Temperature (°C)")
        plt.grid(True)
        plt.show()

# ==============================
# Update fields dynamically
# ==============================
def update_fields(choice):
    for lbl in label_widgets.values():
        lbl.grid_remove()
    for entry in entry_widgets.values():
        entry.grid_remove()

    visible = []
    if choice == 1:
        visible = [("T0 (°C):", "T0"), ("Tl (°C):", "Tl")]
    elif choice == 2:
        visible = [("T0 (°C):", "T0"), ("Tl (°C):", "Tl"),
                   ("qv (W/m³):", "qv"), ("k (W/m·K):", "K"), ("L (m):", "L")]
    elif choice == 3:
        visible = [("T0 (°C):", "T0"), ("Tl (°C):", "Tl")]
    elif choice == 4:
        visible = [("q (W/m²):", "q"), ("Tl (°C):", "Tl"),
                   ("k (W/m·K):", "K"), ("L (m):", "L")]
    elif choice == 5:
        visible = [("T∞ (°C):", "Tinf"), ("Tl (°C):", "Tl"),
                   ("L (m):", "L"), ("k (W/m·K):", "K"), ("h (W/m²·K):", "h")]

    for i, (label, key) in enumerate(visible, start=2):
        label_widgets[label].grid(row=i, column=0, sticky="w", padx=2, pady=5)
        entry_widgets[key].grid(row=i, column=1, sticky="w", pady=5)

# ==============================
# Output display helper
# ==============================
def show_output(text):
    output_box.configure(state="normal")
    output_box.delete("1.0", "end")
    output_box.insert("end", text)
    output_box.configure(state="disabled")

# ==============================
# Light/Dark toggle
# ==============================
def toggle_theme():
    # Get current appearance and normalize to lowercase for safe comparison
    current = ctk.get_appearance_mode()
    cur = current.lower() if isinstance(current, str) else "dark"

    # Decide new mode and the button text should say what happens *if you press it*
    if cur == "dark":
        new_mode = "light"
        btn_text = "Switch to Dark Mode"
    else:
        new_mode = "dark"
        btn_text = "Switch to Light Mode"

    # Apply and update the button text
    ctk.set_appearance_mode(new_mode)
    theme_button.configure(text=btn_text)


# ==============================
# MAIN GUI
# ==============================
app = ctk.CTk()
app.title("1-D Heat Equation Solver")
app.geometry("800x700")

frame = ctk.CTkFrame(app)
frame.pack(fill="both", expand=True, padx=16, pady=12)

# Case selector
ctk.CTkLabel(frame, text="Select Case:").grid(row=0, column=0, sticky="w", pady=6)
case_var = ctk.IntVar(value=1)
case_menu = ctk.CTkOptionMenu(frame, variable=case_var,
                              values=["1", "2", "3", "4", "5"],
                              command=lambda v: update_fields(int(v)))
case_menu.grid(row=0, column=1, sticky="w", pady=6)

# Number of Points
ctk.CTkLabel(frame, text="Number of Points:").grid(row=1, column=0, sticky="w", pady=6)
points_entry = ctk.CTkEntry(frame, placeholder_text="e.g. 10")
points_entry.grid(row=1, column=1, sticky="w", pady=6)

# Entry variables
T0_var, Tl_var, qv_var, q_var, K_var, L_var, h_var, Tinf_var = \
    (ctk.StringVar() for _ in range(8))

entry_widgets = {
    "T0": ctk.CTkEntry(frame, textvariable=T0_var),
    "Tl": ctk.CTkEntry(frame, textvariable=Tl_var),
    "qv": ctk.CTkEntry(frame, textvariable=qv_var),
    "q": ctk.CTkEntry(frame, textvariable=q_var),
    "K": ctk.CTkEntry(frame, textvariable=K_var),
    "L": ctk.CTkEntry(frame, textvariable=L_var),
    "h": ctk.CTkEntry(frame, textvariable=h_var),
    "Tinf": ctk.CTkEntry(frame, textvariable=Tinf_var)
}

label_widgets = {
    "T0 (°C):": ctk.CTkLabel(frame, text="T0 (°C):"),
    "Tl (°C):": ctk.CTkLabel(frame, text="Tl (°C):"),
    "qv (W/m³):": ctk.CTkLabel(frame, text="qv (W/m³):"),
    "q (W/m²):": ctk.CTkLabel(frame, text="q (W/m²):"),
    "k (W/m·K):": ctk.CTkLabel(frame, text="k (W/m·K):"),
    "L (m):": ctk.CTkLabel(frame, text="L (m):"),
    "h (W/m²·K):": ctk.CTkLabel(frame, text="h (W/m²·K):"),
    "T∞ (°C):": ctk.CTkLabel(frame, text="T∞ (°C):")
}

# Run button
ctk.CTkButton(frame, text="Run Solver", command=run_solver).grid(
    row=10, column=1, columnspan=1, pady=10
)

# Theme toggle
theme_button = ctk.CTkButton(frame, text="Switch to Light Mode", command=toggle_theme)
theme_button.grid(row=11, column=1, columnspan=1, pady=5)

# Output box
output_box = ctk.CTkTextbox(frame, height=260)
output_box.grid(row=12, column=0, columnspan=2, pady=6, sticky="nsew")
output_box.configure(state="disabled")

# Make layout stretchable
frame.grid_columnconfigure(1, weight=1)
frame.grid_rowconfigure(12, weight=1)

# Initialize default fields (Case 1)
update_fields(1)

app.mainloop()
