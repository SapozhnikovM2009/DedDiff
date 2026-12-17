import time
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import MultipleLocator

rng = np.random.default_rng()

# ==============================================================================
# ЭКСПЕРИМЕНТ 1: Вероятность ошибки от числа запусков (r = 1..10)
# ==============================================================================
N_MATRIX = 50
runs_list = list(range(1, 11))
N_TRIALS = 100

def freivalds_check_fast(A, B, C, runs, rng):
    """Векторизованная проверка Фрейвальдса (для быстрого статистического теста)."""
    n = A.shape[0]
    X = rng.integers(0, 2, size=(n, runs), dtype=np.int64)
    lhs = C @ X
    rhs = A @ (B @ X)
    return np.array_equal(lhs, rhs)

print("--- Эксперимент 1: Вероятность ошибки ---")
err_rate = []

for runs in runs_list:
    errors = 0
    for _ in range(N_TRIALS):
        A = rng.integers(0, 2, size=(N_MATRIX, N_MATRIX), dtype=np.int64)
        B = rng.integers(0, 2, size=(N_MATRIX, N_MATRIX), dtype=np.int64)
        C = A @ B
        
        # Портим один случайный элемент
        i0, j0 = rng.integers(0, N_MATRIX, size=2)
        C[i0, j0] += 1
        
        if freivalds_check_fast(A, B, C, runs, rng):
            errors += 1
            
    prob = errors / N_TRIALS
    err_rate.append(prob)
    print(f"runs={runs:2d}:  ошибок {errors:3d}/{N_TRIALS}  →  P = {prob:.3f}")

# График 1
fig1, ax1 = plt.subplots(figsize=(9, 7))
ax1.plot(runs_list, err_rate, 'o-', color='tab:purple', linewidth=2, label='Эксперимент')
theory = 0.5 ** np.array(runs_list)
ax1.plot(runs_list, theory, 'x--', color='gray', linewidth=1.5, label=r'Теория $2^{-r}$')

ax1.set_xlabel('Количество запусков Фрейвальдса (r)')
ax1.set_ylabel('Вероятность ошибки алгоритма')
ax1.set_title(f'Вероятность ошибки Фрейвальдса vs число запусков\n'
              f'(матрицы {N_MATRIX}×{N_MATRIX}, {N_TRIALS} испытаний на точку)')
ax1.set_xticks(runs_list)

max_y = max(max(err_rate), max(theory))
ax1.set_ylim(-0.02, max_y + 0.05)
ax1.yaxis.set_major_locator(MultipleLocator(0.05))
ax1.yaxis.set_minor_locator(MultipleLocator(0.01))
ax1.grid(True, which='major', alpha=0.4)
ax1.grid(True, which='minor', alpha=0.15, linestyle=':')
ax1.legend()

plt.tight_layout()
plt.savefig("freivalds_error.png", dpi=150, bbox_inches="tight")
print("График 1 сохранён: freivalds_error.png\n")


# ==============================================================================
# ЭКСПЕРИМЕНТ 2: Время работы (Наивный O(n^3) vs Фрейвальдс O(r * n^2))
# ==============================================================================
def naive_verify(A, B, C):
    """Классическое наивное перемножение за O(n^3) и сравнение с C."""
    n = len(A)
    for i in range(n):
        row_A = A[i]
        row_C = C[i]
        for j in range(n):
            total = 0
            for k in range(n):
                total += row_A[k] * B[k][j]
            if total != row_C[j]:
                return False
    return True

def mat_vec_mul(M, x):
    """Умножение матрицы n×n на вектор длины n за O(n^2)."""
    n = len(M)
    res = [0] * n
    for i in range(n):
        row = M[i]
        total = 0
        for j in range(n):
            if x[j]:
                total += row[j]
        res[i] = total
    return res

def freivalds_verify_pure(A, B, C, runs, rng):
    """Алгоритм Фрейвальдса за O(r * n^2) на чистом Python."""
    n = len(A)
    for _ in range(runs):
        x = rng.integers(0, 2, size=n).tolist()
        Bx = mat_vec_mul(B, x)
        ABx = mat_vec_mul(A, Bx)
        Cx = mat_vec_mul(C, x)
        if ABx != Cx:
            return False
    return True

print("--- Эксперимент 2: Сравнение времени работы (подождите ~15-20 сек) ---")
sizes = list(range(50, 501, 50))
RUNS_TIME = 8
REPEATS = 3  # Усредняем по 3 замерам для каждого размера

naive_times = []
freivalds_times = []

for n in sizes:
    t_naive_sum = 0.0
    t_frei_sum = 0.0
    
    for _ in range(REPEATS):
        A_np = rng.integers(0, 2, size=(n, n), dtype=np.int64)
        B_np = rng.integers(0, 2, size=(n, n), dtype=np.int64)
        # Берём верную матрицу C, чтобы наивный алгоритм прошёл все n^3 операций до конца
        C_np = A_np @ B_np
        
        A_list = A_np.tolist()
        B_list = B_np.tolist()
        C_list = C_np.tolist()
        
        # Замер наивного алгоритма
        t0 = time.perf_counter()
        naive_verify(A_list, B_list, C_list)
        t_naive_sum += (time.perf_counter() - t0)
        
        # Замер Фрейвальдса (8 запусков)
        t0 = time.perf_counter()
        freivalds_verify_pure(A_list, B_list, C_list, RUNS_TIME, rng)
        t_frei_sum += (time.perf_counter() - t0)
        
    avg_naive = t_naive_sum / REPEATS
    avg_frei = t_frei_sum / REPEATS
    naive_times.append(avg_naive)
    freivalds_times.append(avg_frei)
    print(f"n={n:3d}:  Наивный = {avg_naive:.4f} с  |  Фрейвальдс (r={RUNS_TIME}) = {avg_frei:.4f} с")

# График 2
fig2, ax2 = plt.subplots(figsize=(9, 6))
ax2.plot(sizes, naive_times, 's-', color='tab:red', linewidth=2, label=r'Наивная проверка $O(n^3)$')
ax2.plot(sizes, freivalds_times, 'o-', color='tab:blue', linewidth=2, label=f'Фрейвальдс, {RUNS_TIME} запусков $O(r \\cdot n^2)$')

ax2.set_xlabel('Размер матрицы (n × n)')
ax2.set_ylabel('Среднее время выполнения (секунды)')
ax2.set_title(f'Сравнение времени проверки перемножения матриц\n'
              f'(Наивный алгоритм vs {RUNS_TIME} запусков Фрейвальдса)')
ax2.set_xticks(sizes)
ax2.grid(True, alpha=0.35)
ax2.legend()

plt.tight_layout()
plt.savefig("freivalds_time.png", dpi=150, bbox_inches="tight")
print("График 2 сохранён: freivalds_time.png")
