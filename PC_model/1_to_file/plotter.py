import pandas as pd
import matplotlib.pyplot as plt

filename = "output.txt"

# Чтение файла
df = pd.read_csv(
    filename,
    sep=r"\s+",   # пробелы/табуляции по умолчанию
    skiprows=0,
    engine="python"
)

# Имена переменных
df.columns = ["Время", "Напряжение двигателя, u_и", "Скорость движения клапана, μ\'", "Положение клапана, μ", "Температура печи, θ"]

time = df["Время"]
variables = ["Напряжение двигателя, u_и", "Скорость движения клапана, μ\'", "Положение клапана, μ", "Температура печи, θ"]

# Построение 4 сабплотов
fig, axes = plt.subplots(2, 2, figsize=(12, 8), sharex=True)

for ax, var in zip(axes.flat, variables):
    ax.plot(time, df[var], linewidth=1.5)
    ax.set_title(var)
    ax.set_xlabel("Время, с")
    ax.grid(True, alpha=0.3)

axes[0, 0].set_ylabel("Значение, В")
axes[0, 1].set_ylabel("Значение, %/с")
axes[1, 0].set_ylabel("Значение, %")
axes[1, 1].set_ylabel("Значение, °С")

fig.suptitle("Переходные процессы", fontsize=14)
fig.tight_layout()
plt.show()