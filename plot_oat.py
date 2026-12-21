import csv
import matplotlib.pyplot as plt

cols = ["tempo", "alfa_L", "beta_L", "gamma_L", "delta_L",
        "alfa_A", "beta_A", "gamma_A", "delta_A"]
dados = {c: [] for c in cols}

with open("sensibilidade.csv", newline="") as f:
    for linha in csv.DictReader(f):
        for c in cols:
            dados[c].append(float(linha[c]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

# Sensibilidade das Presas (L)
ax1.plot(dados["tempo"], dados["alfa_L"], label=r"$\alpha$")
ax1.plot(dados["tempo"], dados["beta_L"], label=r"$\beta$")
ax1.plot(dados["tempo"], dados["gamma_L"], label=r"$\gamma$")
ax1.plot(dados["tempo"], dados["delta_L"], label=r"$\delta$")
ax1.set_title("Sensibilidade Normalizada — Presas (L)")
ax1.set_xlabel("Tempo (t)")
ax1.set_ylabel(r"$S_{L, p}(t)$")
ax1.legend()
ax1.grid(True)

# Sensibilidade dos Predadores (A)
ax2.plot(dados["tempo"], dados["alfa_A"], label=r"$\alpha$")
ax2.plot(dados["tempo"], dados["beta_A"], label=r"$\beta$")
ax2.plot(dados["tempo"], dados["gamma_A"], label=r"$\gamma$")
ax2.plot(dados["tempo"], dados["delta_A"], label=r"$\delta$")
ax2.set_title("Sensibilidade Normalizada — Predadores (A)")
ax2.set_xlabel("Tempo (t)")
ax2.set_ylabel(r"$S_{A, p}(t)$")
ax2.legend()
ax2.grid(True)

plt.tight_layout()
plt.show()