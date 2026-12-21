import csv
import matplotlib.pyplot as plt

tempo, presa, predador = [], [], []

with open("dados.csv", newline="") as f:
    leitor = csv.DictReader(f)
    for linha in leitor:
        tempo.append(float(linha["tempo"]))
        presa.append(float(linha["presa"]))
        predador.append(float(linha["predador"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

#Populações ao longo do tempo
ax1.plot(tempo, presa, label="Presas (L)")
ax1.plot(tempo, predador, label="Predadores (A)")
ax1.set_xlabel("Tempo (t)")
ax1.set_ylabel("População")
ax1.set_title("Lotka-Volterra — Evolução Temporal (RK4)")
ax1.legend()
ax1.grid(True)

#Retrato de fase
ax2.plot(presa, predador, color="purple")
ax2.set_xlabel("Presas (L)")
ax2.set_ylabel("Predadores (A)")
ax2.set_title("Retrato de Fase (A vs L)")
ax2.grid(True)

plt.tight_layout()
plt.show()