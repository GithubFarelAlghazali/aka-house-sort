import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

# 1. Baca data hasil pengukuran dari C++
try:
    df = pd.read_csv('hasil_benchmark.csv')
except FileNotFoundError:
    print("Error: File 'hasil_benchmark.csv' belum ada. Jalankan program C++ terlebih dahulu!")
    exit()

# Definisi kasus uji: (suffix kolom CSV, label di legend, gaya garis, marker)
CASES = [
    ('Best',    'Best',    '-',  'o'),
    ('Avg',     'Average', '--', '^'),
    ('Worst',   'Worst',   ':',  's'),
]

# Definisi algoritma: (prefix kolom CSV, nama, warna)
ALGORITHMS = [
    ('ShellSort', 'Shell Sort (Iteratif)', '#e74c3c'),
    ('QuickSort', 'Quick Sort (Rekursif)', '#2980b9'),
]

# 2. Buat kanvas dengan 2 subplot berdampingan (1 baris, 2 kolom)
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 7.2))

# Jarak vertikal label (satuan titik) untuk 3 kasus, diurutkan dari nilai terbesar
LABEL_DY = [16, 0, -16]


def draw_case(ax, column_suffix, fmt):
    """Gambar 6 garis (2 algoritma x 3 kasus) pada satu sumbu,
    lalu beri label angka pada titik terakhir tiap garis.
    Mengembalikan nilai minimum agar pemanggil bisa memilih skala sumbu-y."""
    last = len(df) - 1
    min_val = float('inf')

    for prefix, name, color in ALGORITHMS:
        series = []
        for suffix, case_label, linestyle, marker in CASES:
            col = f'{prefix}_{suffix}_{column_suffix}'
            if col not in df.columns:
                print(f"Warning: kolom '{col}' tidak ditemukan di hasil_benchmark.csv")
                continue
            ax.plot(df['N'], df[col], color=color, linestyle=linestyle, marker=marker,
                    linewidth=2.4, markersize=6, label=f'{name} - {case_label}')
            series.append((case_label, col))
            min_val = min(min_val, df[col].min())

        # Posisi label diurutkan sesuai besar kecilnya nilai agar tidak saling menimpa
        values = [df[col][last] for _, col in series]
        order = sorted(range(len(series)), key=lambda i: values[i], reverse=True)
        dy = {idx: LABEL_DY[rank] for rank, idx in enumerate(order)}

        for i, (_, col) in enumerate(series):
            ax.annotate(fmt.format(df[col][last]),
                        (df['N'][last], df[col][last]),
                        textcoords='offset points', xytext=(10, dy[i]),
                        ha='left', va='center', fontsize=8, fontweight='bold', color=color)

    return min_val


def pad_xaxis(ax):
    """Sisakan ruang di sebelah kanan agar label titik terakhir tidak terpotong."""
    n_min, n_max = df['N'].min(), df['N'].max()
    span = n_max - n_min
    if span <= 0:
        span = max(1.0, n_max * 0.2)
    ax.set_xlim(n_min, n_max + span * 0.22)


# ==============================================================================
# GRAFIK 1 (KIRI): WAKTU EKSEKUSI (MILIDETIK)
# ==============================================================================
min_time = draw_case(ax1, 'ms', '{:.2f} ms')
ax1.set_title('Waktu Eksekusi: Best vs Average vs Worst Case (ms)',
              fontsize=12, fontweight='bold', pad=12)
ax1.set_xlabel('Ukuran Dataset (N)', fontsize=10.5)
log_time = min_time > 0  # skala log hanya bila semua nilai > 0
if log_time:
    ax1.set_yscale('log')
ax1.set_ylabel('Waktu Eksekusi (milidetik' + (', skala log' if log_time else '') + ')',
               fontsize=10.5)
ax1.xaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax1.grid(True, linestyle='--', alpha=0.6, which='both')
ax1.legend(fontsize=8.5, loc='upper left', ncol=2, framealpha=0.9)
pad_xaxis(ax1)
if log_time:
    _lo, _hi = ax1.get_ylim()
    ax1.set_ylim(_lo, _hi * 1.9)  # ruang untuk label titik terakhir

# ==============================================================================
# GRAFIK 2 (KANAN): JUMLAH PERBANDINGAN ELEMEN (COMPARISONS)
# ==============================================================================
min_comp = draw_case(ax2, 'Comp', '{:,.0f}')
ax2.set_title('Jumlah Perbandingan: Best vs Average vs Worst Case',
              fontsize=12, fontweight='bold', pad=12)
ax2.set_xlabel('Ukuran Dataset (N)', fontsize=10.5)
log_comp = min_comp > 0  # skala log hanya bila semua nilai > 0
if log_comp:
    ax2.set_yscale('log')
ax2.set_ylabel('Jumlah Perbandingan (Kali' + (', skala log' if log_comp else '') + ')',
               fontsize=10.5)
ax2.xaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax2.yaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax2.grid(True, linestyle='--', alpha=0.6, which='both')
ax2.legend(fontsize=8.5, loc='upper left', ncol=2, framealpha=0.9)
pad_xaxis(ax2)
if log_comp:
    _lo, _hi = ax2.get_ylim()
    ax2.set_ylim(_lo, _hi * 1.9)  # ruang untuk label titik terakhir

# 3. Judul utama, keterangan kasus uji, & simpan gambar
fig.suptitle('Analisis Kompleksitas Empiris: Shell Sort (Iteratif) vs Quick Sort (Rekursif)',
             fontsize=14, fontweight='bold', y=0.985)

# Catatan analisis: dominasi nilai bedrooms dihitung langsung dari dataset
try:
    houses = pd.read_csv('house_prices.csv', usecols=['bedrooms'])
    counts = houses['bedrooms'].value_counts()
    catatan_dom = (f"Catatan: {counts.iloc[0] / len(houses):.0%} baris memiliki bedrooms = {counts.index[0]} "
                   f"(nilai terbanyak), sehingga susunan terbalik tidak selalu lebih berat dari data acak (Shell Sort) "
                   f"dan data terurut bukan yang tercepat untuk Quick Sort.")
except Exception:
    catatan_dom = ("Catatan: dataset didominasi satu nilai bedrooms, sehingga susunan terbalik tidak selalu "
                   "lebih berat dari data acak (Shell Sort) dan data terurut bukan yang tercepat untuk Quick Sort.")

catatan = ("Kasus uji (dihasilkan otomatis dari data asli, berlaku untuk semua input N):\n"
           "Best  = data sudah terurut sesuai arah   |   Average = data diacak (seed tetap)   |   "
           "Worst = Shell: data terurut terbalik, Quick: seluruh nilai bedrooms sama (partisi tidak seimbang -> O(n^2))\n"
           + catatan_dom)
fig.text(0.5, 0.012, catatan, ha='center', va='bottom', fontsize=8.5, color='#555555')

plt.tight_layout(rect=[0, 0.105, 1, 0.95])
plt.savefig('grafik_sorting_lengkap.png', dpi=300)
print("Grafik berhasil disimpan sebagai 'grafik_sorting_lengkap.png'")
plt.show()
