
import matplotlib.pyplot as plt
import re

def load_data(fn):
    res = []
    cur = None
    with open(fn, 'r', encoding='utf-8') as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#') or line.startswith('ID') or line.startswith('Эмпирический'):
                continue

            if line.startswith('N='):
                if cur:
                    res.append(cur)
                match = re.match(r'N=(\d+)\s+\(([^)]+)\)', line)
                if match:
                    cur = {'n': int(match.group(1)), 'type': match.group(2)}
            elif '|' in line and cur:
                parts = [p.strip() for p in line.split('|')]
                if len(parts) >= 3:
                    name = parts[0].strip()
                    time = float(parts[1].replace('мс', '').strip())
                    cmp = int(parts[2].replace('ср.', '').strip())
                    cur[name] = time
                    cur[name + '_cmp'] = cmp
    if cur:
        res.append(cur)
    return res

def plot_time(data, dtype, save_name):
    subset = [d for d in data if d['type'] == dtype]
    if not subset:
        return

    x = [d['n'] for d in subset]
    algos = ['QUICKSORT', 'MERGESORT', 'STRING QUICKSORT', 'STRING MERGESORT (LCP)', 'MSD RADIX SORT', 'MSD RADIX + QUICK']
    colors = ['#FF6B6B', '#4ECDC4', '#45B7D1', '#FFA07A', '#98D8C8', '#F7DC6F']

    plt.figure(figsize=(10, 6))
    for algo, color in zip(algos, colors):
        y = [d.get(algo, 0) for d in subset]
        plt.plot(x, y, marker='.', label=algo, color=color)

    plt.title(f'Время выполнения ({dtype})')
    plt.xlabel('Размер массива')
    plt.ylabel('Время (мс)')
    plt.legend(fontsize=8)
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(save_name, dpi=150)
    plt.close()

def plot_cmp(data, dtype, save_name):
    subset = [d for d in data if d['type'] == dtype]
    if not subset:
        return

    x = [d['n'] for d in subset]
    algos = ['QUICKSORT', 'MERGESORT', 'STRING QUICKSORT', 'STRING MERGESORT (LCP)']
    colors = ['#FF6B6B', '#4ECDC4', '#45B7D1', '#FFA07A']

    plt.figure(figsize=(10, 6))
    for algo, color in zip(algos, colors):
        y = [d.get(algo + '_cmp', 0) for d in subset]
        plt.plot(x, y, marker='s', label=algo, color=color)

    plt.title(f'Посимвольные сравнения ({dtype})')
    plt.xlabel('Размер массива')
    plt.ylabel('Количество сравнений')
    plt.legend(fontsize=8)
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(save_name, dpi=150)
    plt.close()

def summary(data):
    print("\n" + "="*80)
    print("ИТОГОВЫЕ РЕЗУЛЬТАТЫ (n=3000)")
    print("="*80)
    algos = ['QUICKSORT', 'MERGESORT', 'STRING QUICKSORT', 'STRING MERGESORT (LCP)', 'MSD RADIX SORT', 'MSD RADIX + QUICK']
    types = ['Случайные', 'Обратно отсорт.', 'Почти отсорт.']

    for tp in types:
        print(f"\n[{tp}]")
        row = [d for d in data if d['n'] == 3000 and d['type'] == tp]
        if row:
            r = row[0]
            print(f"{'Алгоритм':<25} {'Время (мс)':>12} {'Сравнения':>12}")
            for algo in algos:
                t = r.get(algo, 0)
                c = r.get(algo + '_cmp', 0)
                print(f"{algo:<25} {t:>12.2f} {c:>12}")

if __name__ == '__main__':
    print("Загрузка данных...")
    data = load_data('results.txt')
    if not data:
        print("Ошибка: нет данных!")
        exit(1)

    print(f"Загружено {len(data)} записей")
    summary(data)

    print("\nГенерация графиков...")
    for tp in ['Случайные', 'Обратно отсорт.', 'Почти отсорт.']:
        plot_time(data, tp, f'time_{tp}.png')
        plot_cmp(data, tp, f'cmp_{tp}.png')

    print("Готово! Сохранены: time_*.png, cmp_*.png")