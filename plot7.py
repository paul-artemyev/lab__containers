import pandas as pd
import matplotlib.pyplot as plt
import os

os.makedirs("plots", exist_ok=True)

df = pd.read_csv("data/random_access.csv")

plt.figure(figsize=(14, 8))
plt.plot(df['size_bytes'] / 1024, df['std_vector_ns'], 'o-', label='std::vector', color='blue', markersize=4)
plt.plot(df['size_bytes'] / 1024, df['subvector_ns'], 's-', label='subvector', color='red', markersize=4)

cache_sizes = [32, 256, 8192]
cache_labels = ['L1 (32KB)', 'L2 (256KB)', 'L3 (8MB)']
cache_colors = ['green', 'orange', 'purple']
for size, label, color in zip(cache_sizes, cache_labels, cache_colors):
    plt.axvline(x=size, color=color, linestyle='--', alpha=0.7, label=label, linewidth=2)

plt.xscale('log')
plt.yscale('log')  # <-- добавлен логарифмический масштаб по вертикали
plt.title("Среднее время доступа к произвольному элементу (влияние кэша)", fontsize=14)
plt.xlabel("Размер массива (КБ)", fontsize=12)
plt.ylabel("Время доступа (нс)", fontsize=12)
plt.grid(True, alpha=0.3, which='both')  # which='both' показывает сетку для мелких делений
plt.legend(fontsize=10)
plt.tight_layout()
plt.savefig("plots/07_random_access_cache.png", dpi=150)
plt.close()

print("График 7 сохранён в plots/07_random_access_cache.png")