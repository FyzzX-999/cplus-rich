# rich.cp v0.6.0

Tampilan terminal yang rapi untuk [C+](https://github.com/RydzzKen/Cplus), terinspirasi
library Rich di Python. Menyediakan warna ANSI biasa/256/truecolor, panel, tabel,
bar progres, spinner, tree, pemotongan/perataan teks, dan penyorot sintaks C+.
Satu file (`rich.cp`), tanpa dependensi eksternal maupun modul tambahan.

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
Versi source di folder ini adalah **0.6.0**; versi yang dipasang dari registry
mengikuti versi yang tercatat di registry.

## Pakai

```cplus
import "rich"

print(rich.panel("Info", ["Halo dari C+"], "cyan"))
print(rich.table("Pengguna", ["ID", "Nama"], [[1, "Andi"], [2, "Siti"]], "cyan"))
print(rich.rgb("RGB", 255, 120, 0))
print(rich.tree(["src", "lib", "README.md"]))
print(rich.success("Selesai"))
```

## API

Fungsi render mengembalikan string untuk `print(...)`; `visible_len(...)`
mengembalikan panjang tampak dalam byte. Argumen `style` yang kosong atau tidak
dikenal tidak mengubah teks.

| Fungsi | Keterangan |
|---|---|
| `color(text, style)` | warna/gaya ANSI bernama |
| `color256(text, fg[, bg])`, `background256(text, bg)` | warna palet 256 |
| `rgb(text, r, g, b[, bg_r, bg_g, bg_b])`, `background_rgb(text, r, g, b)` | truecolor |
| `visible_len(text)`, `strip_ansi(text)` | ukur teks atau hapus ANSI CSI |
| `truncate(text, width[, suffix])` | potong berdasarkan byte tampak; default suffix `...` |
| `align(text, width, mode[, pad])` | rata `left`, `right`, atau `center` |
| `rule(title, width, style)` | garis pemisah dengan judul di tengah |
| `panel(title, lines, style)` | kotak sudut membulat; `lines` berupa array string |
| `ascii_panel(title, lines, style)` | sama, dengan border ASCII |
| `table(title, header, rows, style)` | tabel; angka rata kanan; `rows` array dari array |
| `ascii_table(header, rows, style)` | sama, dengan border ASCII, tanpa judul |
| `progress_bar(label, current, total, width, style)` | bar progres `━` |
| `ascii_progress(current, total, width, style)` | bar progres `[####----]` |
| `spinner(frame[, style])`, `ascii_spinner(frame[, style])` | frame spinner Unicode/ASCII |
| `tree(items[, style])`, `ascii_tree(items[, style])` | daftar dengan konektor tree |
| `syntax(code)` | sorot sintaks sederhana dengan nomor baris |
| `elapsed(seconds)` | format `0:00:02` |
| `clear_line()` | awalan untuk menimpa baris sebelumnya (animasi) |
| `bullets(items)` | daftar berawalan `* ` |
| `success(t)`, `error(t)`, `warning(t)`, `info(t)` | penanda status berwarna |

**Warna bernama:** `black`, `red`, `green`, `yellow`, `blue`, `magenta`, `cyan`,
`white`, `gray`; `bright_red` dan varian `bright_*` juga tersedia. Gunakan
`on_red` / `on_bright_blue` untuk latar dan awalan `bold_` untuk tebal, mis.
`bold_red`, `bold_on_blue`. Gaya mandiri: `bold`, `dim`, `italic`, `underline`.

`color256`/`background256` menerima indeks integer `0..255`; `rgb` menerima
komponen integer `0..255` dan bisa diberi tiga argumen latar opsional (isi
ketiganya sekaligus).
Truecolor memerlukan terminal yang mendukung warna 24-bit.

`visible_len`, `align`, `truncate`, tabel, dan panel mengabaikan ANSI CSI saat
mengukur lebar. Pengukuran C+ tetap berbasis byte, bukan lebar grapheme/terminal;
gunakan ASCII untuk teks sel/baris yang perlu rata. `strip_ansi` menghapus
urutan ANSI CSI, bukan OSC hyperlinks.

### Animasi bar progres

```cplus
import "rich"
import "time"

for k in range(0, 21) {
  let line = rich.progress_bar("Downloading...", k, 20, 20, "green")
  if k > 0 { line = rich.clear_line() + line }
  print(line)
  time.sleep_ms(100)
}
```

`spinner(frame)` dan `ascii_spinner(frame)` memberi satu frame berdasarkan
indeks (tidak melakukan animasi sendiri). `tree(items)` dan `ascii_tree(items)`
merender daftar satu tingkat.

## Batasan

- `len()` dan `substr()` di C+ bekerja per byte, jadi isi tabel/panel yang diukur sebaiknya ASCII.
  Huruf beraksen atau emoji dapat menggeser border. Karakter border sendiri aman.
- Penyorot sintaks sederhana, bukan parser: mengenali komentar, string multi-baris,
  angka desimal/eksponen, keyword dan builtin C+ v0.4, serta nama fungsi setelah `fn`.
- Warna butuh terminal yang mendukung ANSI (termasuk Termux).
- 256-color dan truecolor hanya tampil sesuai kemampuan terminal; warna dasar ANSI lebih portabel.
- Baris yang lebih lebar dari terminal akan membungkus; kecilkan `width` bar progres
  di layar sempit supaya `clear_line()` menimpa dengan benar.

## Lisensi

[MIT](LICENSE)
