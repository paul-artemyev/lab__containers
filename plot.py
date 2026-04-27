#!/usr/bin/env python3
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

# Создаём папку для графиков
os.makedirs("plots", exist_ok=True)

def plot_with_fit(filename, x_col, y_cols, labels=None, title="", xlabel="", ylabel="", logx=False, logy=False):
    """Строит график с линиями тренда"""
    df = pd.read_csv(filename)
    plt.figure(figsize=(12, 8))
    
    colors = ['blue', 'red', 'green', 'orange', 'purple', 'brown']
    
    for i, col in enumerate(y_cols):
        label = labels[i] if labels else col
        color = colors[i % len(colors)]
        plt.plot(df[x_col], df[col], 'o-', label=label, color=color, markersize=4)
        
        # Добавляем линию тренда
        if len(df) > 1:
            z = np.polyfit(df[x_col], df[col], 1)
            p = np.poly1d(z)
            plt.plot(df[x_col], p(df[x_col]), '--', color=color, alpha=0.5,
                    label=f'{label} (fit: {z[0]:.2e}x + {z[1]:.3f})')
    
    plt.title(title, fontsize=14)
    plt.xlabel(xlabel, fontsize=12)
    plt.ylabel(ylabel, fontsize=12)
    if logx:
        plt.xscale('log')
    if logy:
        plt.yscale('log')
    plt.grid(True, alpha=0.3)
    plt.legend(fontsize=10)
    plt.tight_layout()
    plt.savefig(f"plots/{title.replace(' ', '_').lower()}.png", dpi=150)
    plt.close()

# Пункт 0: push_back capacity
print("Строю график 0: push_back capacity...")
df_std = pd.read_csv("data/push_back_std_vector.csv")
df_sub = pd.read_csv("data/push_back_subvector.csv")

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

ax1.plot(df_std['i'], df_std['size'], 'b-', label='size', linewidth=2)
ax1.plot(df_std['i'], df_std['capacity'], 'r--', label='capacity', linewidth=2)
ax1.set_title("std::vector: size и capacity при push_back")
ax1.set_xlabel("Номер итерации")
ax1.set_ylabel("Количество элементов")
ax1.grid(True, alpha=0.3)
ax1.legend()

ax2.plot(df_sub['i'], df_sub['size'], 'b-', label='size', linewidth=2)
ax2.plot(df_sub['i'], df_sub['capacity'], 'r--', label='capacity', linewidth=2)
ax2.set_title("subvector: size и capacity при push_back")
ax2.set_xlabel("Номер итерации")
ax2.set_ylabel("Количество элементов")
ax2.grid(True, alpha=0.3)
ax2.legend()

plt.tight_layout()
plt.savefig("plots/00_push_back_capacity.png", dpi=150)
plt.close()

# Пункт 1: insert
print("Строю график 1: insert...")
plot_with_fit("data/insert.csv", "N", ["std_vector_us", "subvector_us"],
              ["std::vector", "subvector"],
              "Среднее время вставки в произвольное место",
              "Размер контейнера", "Время (мкс)")

# Пункт 2: erase
print("Строю график 2: erase...")
plot_with_fit("data/erase.csv", "N", ["std_vector_us", "subvector_us"],
              ["std::vector", "subvector"],
              "Среднее время удаления из произвольного места",
              "Размер контейнера", "Время (мкс)")

# Пункт 3: push_front (логарифмический масштаб по осям)
print("Строю график 3: push_front...")
df_push = pd.read_csv("data/push_front.csv")
plt.figure(figsize=(12, 8))

colors = ['blue', 'red', 'green']
columns = ["list_us", "forward_list_us", "subforward_list_us"]
labels = ["std::list", "std::forward_list", "subforward_list"]

for i, (col, label) in enumerate(zip(columns, labels)):
    color = colors[i]
    plt.plot(df_push['N'], df_push[col], 'o-', label=label, color=color, markersize=4)

plt.title("Среднее время добавления в начало списка (на один элемент)", fontsize=14)
plt.xlabel("Размер контейнера", fontsize=12)
plt.ylabel("Время (мкс)", fontsize=12)
plt.xscale('log')
plt.yscale('log')
plt.grid(True, alpha=0.3)
plt.legend(fontsize=10)
plt.tight_layout()
plt.savefig("plots/03_push_front.png", dpi=150)
plt.close()

# Пункт 4: pop_front (логарифмический масштаб по осям)
print("Строю график 4: pop_front...")
df_pop = pd.read_csv("data/pop_front.csv")
plt.figure(figsize=(12, 8))

for i, (col, label) in enumerate(zip(columns, labels)):
    color = colors[i]
    plt.plot(df_pop['N'], df_pop[col], 'o-', label=label, color=color, markersize=4)

plt.title("Среднее время удаления из начала списка (на один элемент)", fontsize=14)
plt.xlabel("Размер контейнера", fontsize=12)
plt.ylabel("Время (мкс)", fontsize=12)
plt.xscale('log')
plt.yscale('log')
plt.grid(True, alpha=0.3)
plt.legend(fontsize=10)
plt.tight_layout()
plt.savefig("plots/04_pop_front.png", dpi=150)
plt.close()

# Пункт 5: tree insert
print("Строю график 5: tree insert...")
plot_with_fit("data/tree_insert.csv", "N",
              ["set_us", "multiset_us", "map_us", "multimap_us", "subset_us"],
              ["std::set", "std::multiset", "std::map", "std::multimap", "subset"],
              "Среднее время вставки в дерево (на один элемент)",
              "Размер контейнера", "Время на элемент (мкс)", logx=True)

# Пункт 6: traversal (логарифмический масштаб по осям)
print("Строю график 6: traversal...")
df_trav = pd.read_csv("data/traversal.csv")
plt.figure(figsize=(12, 8))

colors = ['blue', 'red', 'green', 'orange', 'purple']
columns = ["vector_us", "list_us", "forward_list_us", "set_us", "map_us"]
labels = ["std::vector", "std::list", "std::forward_list", "std::set", "std::map"]

for i, (col, label) in enumerate(zip(columns, labels)):
    color = colors[i]
    plt.plot(df_trav['N'], df_trav[col], 'o-', label=label, color=color, markersize=4)

plt.title("Время обхода контейнера", fontsize=14)
plt.xlabel("Размер контейнера", fontsize=12)
plt.ylabel("Время (мкс)", fontsize=12)
plt.xscale('log')
plt.yscale('log')
plt.grid(True, alpha=0.3)
plt.legend(fontsize=10)
plt.tight_layout()
plt.savefig("plots/06_traversal.png", dpi=150)
plt.close()

# Пункт 7: random access (кэши)
print("Строю график 7: random access...")
df = pd.read_csv("data/random_access.csv")
plt.figure(figsize=(14, 8))
plt.plot(df['size_bytes'] / 1024, df['std_vector_ns'], 'o-', label='std::vector', color='blue', markersize=4)
plt.plot(df['size_bytes'] / 1024, df['subvector_ns'], 's-', label='subvector', color='red', markersize=4)

# Вертикальные линии для размеров кэша
cache_sizes = [32, 256, 8192]  # L1, L2, L3 в КБ
cache_labels = ['L1 (32KB)', 'L2 (256KB)', 'L3 (8MB)']
cache_colors = ['green', 'orange', 'purple']
for size, label, color in zip(cache_sizes, cache_labels, cache_colors):
    plt.axvline(x=size, color=color, linestyle='--', alpha=0.7, label=label, linewidth=2)

plt.xscale('log')
plt.title("Среднее время доступа к произвольному элементу (влияние кэша)", fontsize=14)
plt.xlabel("Размер массива (КБ)", fontsize=12)
plt.ylabel("Время доступа (нс)", fontsize=12)
plt.grid(True, alpha=0.3)
plt.legend(fontsize=10)
plt.tight_layout()
plt.savefig("plots/07_random_access_cache.png", dpi=150)
plt.close()

print("\n=== Все графики сохранены в папке 'plots/' ===")
print("Готово!")