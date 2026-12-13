import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

# 1. Baca data hasil pengukuran dari C++
try:
    df = pd.read_csv('hasil_benchmark.csv')
except FileNotFoundError:
    print("Error: File 'hasil_benchmark.csv' belum ada. Jalankan Menu 4 di program C++ terlebih dahulu!")
    exit()

# 2. Buat kanvas dengan 2 subplot berdampingan (1 baris, 2 kolom)
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

# ==============================================================================
# GRAFIK 1 (KIRI): WAKTU EKSEKUSI (MILIDETIK)
# ==============================================================================
ax1.plot(df['N'], df['ShellSort_ms'], marker='o', linewidth=2.5, color='#e74c3c', label='Shell Sort (Iteratif)')
ax1.plot(df['N'], df['QuickSort_ms'], marker='s', linewidth=2.5, color='#2980b9', label='Quick Sort (Rekursif)')

for i in range(len(df)):
    ax1.annotate(f"{df['ShellSort_ms'][i]:.2f} ms",
                 (df['N'][i], df['ShellSort_ms'][i]),
                 textcoords="offset points", xytext=(0, 8), ha='center', fontsize=8, color='#c0392b')
    ax1.annotate(f"{df['QuickSort_ms'][i]:.2f} ms",
                 (df['N'][i], df['QuickSort_ms'][i]),
                 textcoords="offset points", xytext=(0, -14), ha='center', fontsize=8, color='#2471a3')

ax1.set_title('Perbandingan Waktu Eksekusi (ms)', fontsize=12, fontweight='bold', pad=12)
ax1.set_xlabel('Ukuran Dataset (N)', fontsize=10.5)
ax1.set_ylabel('Waktu Eksekusi (milidetik)', fontsize=10.5)
ax1.xaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax1.grid(True, linestyle='--', alpha=0.6)
ax1.legend(fontsize=10)

# ==============================================================================
# GRAFIK 2 (KANAN): JUMLAH PERBANDINGAN ELEMEN (COMPARISONS)
# ==============================================================================
ax2.plot(df['N'], df['Shell_Comp'], marker='o', linewidth=2.5, color='#e67e22', label='Shell Sort (Iteratif)')
ax2.plot(df['N'], df['Quick_Comp'], marker='s', linewidth=2.5, color='#27ae60', label='Quick Sort (Rekursif)')

for i in range(len(df)):
    ax2.annotate(f"{df['Shell_Comp'][i]:,}",
                 (df['N'][i], df['Shell_Comp'][i]),
                 textcoords="offset points", xytext=(0, 8), ha='center', fontsize=8, color='#d35400')
    ax2.annotate(f"{df['Quick_Comp'][i]:,}",
                 (df['N'][i], df['Quick_Comp'][i]),
                 textcoords="offset points", xytext=(0, -14), ha='center', fontsize=8, color='#1e8449')

ax2.set_title('Perbandingan Jumlah Operasi Perbandingan (Comparisons)', fontsize=12, fontweight='bold', pad=12)
ax2.set_xlabel('Ukuran Dataset (N)', fontsize=10.5)
ax2.set_ylabel('Jumlah Perbandingan (Kali)', fontsize=10.5)
ax2.xaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax2.yaxis.set_major_formatter(ticker.StrMethodFormatter('{x:,.0f}'))
ax2.grid(True, linestyle='--', alpha=0.6)
ax2.legend(fontsize=10)

# 3. Judul Utama & Simpan Gambar
fig.suptitle('Analisis Kompleksitas Empiris: Shell Sort (Iteratif) vs Quick Sort (Rekursif)',
             fontsize=14, fontweight='bold', y=0.98)

plt.tight_layout(rect=[0, 0, 1, 0.94])
plt.savefig('grafik_sorting_lengkap.png', dpi=300)
print("Grafik berhasil disimpan sebagai 'grafik_sorting_lengkap.png'")
plt.show()