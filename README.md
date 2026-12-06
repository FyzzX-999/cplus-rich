# rich

Tampilan terminal yang rapi untuk [C+](https://github.com/RydzzKen/Cplus), terinspirasi
library Rich di Python: panel, tabel, penyorot sintaks, bar progres, dan warna ANSI.
Satu file (`rich.cp`), tanpa dependensi selain modul bawaan `json`.

```
╭───── System Info ─────╮
│ Server Status: ONLINE │
│ Uptime: 99.98%        │
╰───────────────────────╯

          User List
┏━━━━┳━━━━━━━━━━━━━━┳━━━━━━━━┓
┃ ID ┃ Name         ┃ Role   ┃
┡━━━━╇━━━━━━━━━━━━━━╇━━━━━━━━┩
│  1 │ Andi Pratama │ Admin  │
│  2 │ Siti Aminah  │ Editor │
│  3 │ Budi Santoso │ Viewer │
└────┴──────────────┴────────┘
```

## Pasang

Dari [registry C+](https://github.com/RydzzKen/cplus-registry) (setelah modul terdaftar):

```sh
cplus install rich
```

Atau salin `rich.cp` ke folder `modules/` di samping skrip utama kamu.

## Pakai

```cplus
import "rich"

print(rich.panel("Info", ["Halo dari C+"], "cyan"))
print(rich.table("Pengguna", ["ID", "Nama"], [[1, "Andi"], [2, "Siti"]], "cyan"))
print(rich.success("Selesai"))
```

Jalankan contoh lengkap: `cplus examples/demo.cp` (taruh `rich.cp` di `modules/` dulu).

## API

Semua fungsi **mengembalikan string**; tampilkan dengan `print(...)`.
Argumen `style` adalah nama warna; `""` berarti tanpa warna.

| Fungsi | Keterangan |
|---|---|
| `color(text, style)` | warnai teks |
| `rule(title, width, style)` | garis pemisah dengan judul di tengah |
| `panel(title, lines, style)` | kotak sudut membulat; `lines` berupa array string |
| `ascii_panel(title, lines, style)` | sama, dengan border ASCII |
| `table(title, header, rows, style)` | tabel; angka rata kanan; `rows` array dari array |
| `ascii_table(header, rows, style)` | sama, dengan border ASCII, tanpa judul |
| `progress_bar(label, current, total, width, style)` | bar progres `━` |
| `ascii_progress(current, total, width, style)` | bar progres `[####----]` |
| `syntax(code)` | sorot sintaks sederhana dengan nomor baris |
| `elapsed(seconds)` | format `0:00:02` |
| `clear_line()` | awalan untuk menimpa baris sebelumnya (animasi) |
| `bullets(items)` | daftar berawalan `* ` |
| `success(t)`, `error(t)`, `warning(t)`, `info(t)` | penanda status berwarna |

**Warna:** `black`, `red`, `green`, `yellow`, `blue`, `magenta`, `cyan`, `white`, `gray`.
Awali dengan `bold_` untuk tebal (mis. `bold_red`). Gaya: `bold`, `dim`, `italic`, `underline`.
Nama kosong atau tidak dikenal mengembalikan teks apa adanya.

Teks berwarna boleh dipakai di dalam sel tabel atau baris panel; kode warna tidak ikut
dihitung saat mengukur lebar.

### Animasi bar progres

```cplus
import "rich"
import "time"

for k in range(0, 21) {
  time.sleep_ms(100)
  let line = rich.progress_bar("Downloading...", k, 20, 20, "green")
  if k > 0 { line = rich.clear_line() + line }
  print(line)
}
```

## Batasan

- `len()` dan `substr()` di C+ bekerja per byte, jadi isi tabel dan panel sebaiknya ASCII.
  Huruf beraksen atau emoji di dalam sel menggeser border. Karakter border sendiri aman.
- Penyorot sintaks sederhana: mewarnai komentar `#`, string, angka, kata kunci
  (Python dan C+), fungsi bawaan, dan nama fungsi setelah `def`/`fn`/`class`. Bukan parser.
- Warna butuh terminal yang mendukung ANSI (termasuk Termux).
- Karakter ESC dibuat lewat pengurai JSON bawaan karena C+ belum punya escape `\x1b`.
- Baris yang lebih lebar dari terminal akan membungkus; kecilkan `width` bar progres
  di layar sempit supaya `clear_line()` menimpa dengan benar.

## Lisensi

[MIT](LICENSE)
