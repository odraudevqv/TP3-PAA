# Gera o grafico (duas curvas: KMP e BMH) a partir do resultados.csv
# que a opcao 5 do programa grava.
#
# Uso:  python grafico.py [resultados.csv] [grafico.png]
# Precisa do matplotlib:  pip install matplotlib
# (sem Python, abra o resultados.csv no Excel/Google Planilhas e crie o grafico la)

import csv
import sys

import matplotlib.pyplot as plt

arquivo_csv = sys.argv[1] if len(sys.argv) > 1 else "resultados.csv"
arquivo_png = sys.argv[2] if len(sys.argv) > 2 else "grafico.png"

tamanhos = []   # em MB
kmp = []        # em milissegundos
bmh = []

with open(arquivo_csv, newline="") as f:
    for linha in csv.DictReader(f):
        tamanhos.append(int(linha["tamanho_bytes"]) / 1_000_000)
        kmp.append(float(linha["kmp_segundos"]) * 1000)
        bmh.append(float(linha["bmh_segundos"]) * 1000)

plt.figure(figsize=(8, 5))
plt.plot(tamanhos, kmp, marker="o", label="KMP")
plt.plot(tamanhos, bmh, marker="s", label="Boyer-Moore-Horspool")
plt.xlabel("Tamanho do texto (MB)")
plt.ylabel("Tempo de busca (ms)")
plt.title("Tempo de busca x tamanho do texto")
plt.grid(True, alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig(arquivo_png, dpi=150)
print("Grafico salvo em", arquivo_png)
