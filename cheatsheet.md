# Cheatsheet `rich.cp` v0.6.0

Tampilan terminal untuk **C+**: warna ANSI/256/truecolor, panel, tabel, bar progres, spinner, tree, alat teks, dan penyorot sintaks.

- **Modul:** `rich` (satu file `rich.cp`, tanpa dependensi eksternal atau modul tambahan)
- **Versi source di dokumen ini:** `0.6.0` · versi registry mengikuti metadata registry
- **Repo:** [FyzzX-999/cplus-rich](https://github.com/FyzzX-999/cplus-rich) · Lisensi MIT
- **Bahasa C+:** [RydzzKen/Cplus](https://github.com/RydzzKen/Cplus) · **Registry:** [RydzzKen/cplus-registry](https://github.com/RydzzKen/cplus-registry)

> Ini cheatsheet untuk **modul `rich`**. Cheatsheet bahasa C+ itu dokumen terpisah; ringkasan yang relevan saja ada di Lampiran di bagian akhir.

---

## 1. Instalasi & Import

**Lewat registry C+:**

```
cplus install rich
```

Registry memasang file entry `.cp` tunggal. Source lokal di folder ini sudah `0.6.0`; perintah `cplus install rich` akan mengikuti versi/commit yang tercatat di registry dan dapat tertinggal sampai metadata paket registry diperbarui.

**Manual:** salin `rich.cp` ke folder `modules/` di samping skrip utama.

Lalu import di kode:

```
import "rich"
```

Satu file `.cp` = satu modul, dan semua `let`/`fn` tingkat atas diakses lewat nama modul, jadi fungsi dipanggil dengan prefix `rich.` (contoh: `rich.table(...)`). Import ditulis tanpa alias.

Dipakai bersama modul lain:

```
import "rich"
import "time"

print(rich.info("Mulai"))
let t0 = time.clock()        # milidetik sejak program mulai
print(rich.success("Selesai dalam ${time.clock() - t0} ms"))
```

**Aturan utama**

- Fungsi render mengembalikan string → tampilkan dengan `print(...)`; `visible_len()` mengembalikan angka.
- Fungsi berawalan `_` adalah helper internal (jangan dipanggil langsung).
- ANSI CSI **tidak dihitung** saat mengukur lebar, jadi teks berwarna aman dipakai di sel tabel / baris panel.
- Pengukuran string C+ berbasis **byte** → isi tabel/panel sebaiknya **ASCII**.
- Karakter border Unicode aman (hanya diulang, tidak diukur).
- `style` = nama warna, atau `""` untuk tanpa warna.

---

## 2. Daftar Fungsi (ringkas)

| Fungsi | Kegunaan |
|---|---|
| `color(text, style)` | Beri warna/gaya pada teks |
| `color256(text, fg[, bg])` | Warna palet 256 (fg/bg `0..255`) |
| `background256(text, bg)` | Latar palet 256 |
| `rgb(text, r, g, b[, bg_r, bg_g, bg_b])` | Warna truecolor dan latar opsional |
| `background_rgb(text, r, g, b)` | Latar truecolor |
| `visible_len(text)` / `strip_ansi(text)` | Hitung byte tampak / hapus ANSI CSI |
| `truncate(text, width[, suffix])` | Potong teks dengan suffix `...` |
| `align(text, width, mode[, pad])` | Perataan `left`, `right`, `center` |
| `rule(title, width, style)` | Garis pemisah dengan judul |
| `panel(title, lines, style)` | Kotak border Unicode (sudut membulat) |
| `ascii_panel(title, lines, style)` | Kotak border ASCII (`+-|`) |
| `table(title, header, rows, style)` | Tabel Unicode dengan judul |
| `ascii_table(header, rows, style)` | Tabel ASCII (tanpa judul) |
| `progress_bar(label, current, total, width, style)` | Progress bar Unicode |
| `ascii_progress(current, total, width, style)` | Progress bar ASCII |
| `spinner(frame[, style])` / `ascii_spinner(frame[, style])` | Satu frame spinner |
| `tree(items[, style])` / `ascii_tree(items[, style])` | Daftar satu tingkat dengan konektor |
| `syntax(code)` | Highlight kode + nomor baris |
| `elapsed(seconds)` | Format durasi `H:MM:SS` |
| `clear_line()` | Prefix untuk menimpa baris sebelumnya |
| `bullets(items)` | Daftar berpoin `* ` |
| `success(t)` `error(t)` `warning(t)` `info(t)` | Pesan status berlabel |

---

## 3. Warna & Gaya

**Warna dasar**

`black` `red` `green` `yellow` `blue` `magenta` `cyan` `white` `gray`

**Warna terang & latar**

`bright_black` … `bright_white`; `on_red` / `on_bright_blue` untuk latar.
Awali dengan `bold_` untuk menggabungkan tebal, mis. `bold_on_red`.

**Gaya**

`bold` `dim` `italic` `underline`

**Palet lanjutan:** `color256(teks, fg[, bg])` dan `background256(teks, bg)`
memakai indeks integer `0..255`. `rgb(teks, r, g, b[, bg_r, bg_g, bg_b])`
memakai warna truecolor; `background_rgb(teks, r, g, b)` mengatur latar saja.
Semua komponen warna harus integer `0..255`. Terminal harus mendukung mode warna terkait.

**Catatan:** nama kosong (`""`), `nil`, atau nama tidak dikenal → teks dikembalikan **tanpa perubahan**.

```
print(rich.color("Halo", "red"))
print(rich.color("Penting", "bold_yellow"))
print(rich.color("Latar", "bold_on_bright_blue"))
print(rich.color("Miring", "italic"))
print(rich.color256("Warna terminal 256", 196))
print(rich.rgb("Oranye", 255, 128, 0))
print(rich.color("Biasa", ""))          # tidak berubah
```

---

## 4. `color(text, style)`

```
print(rich.color("Selesai!", "bold_green"))
```

- `text` otomatis diubah ke string dengan `str()`.
- Output: `ESC[<kode>m teks ESC[0m`.

### Ukur, bersihkan, potong, dan ratakan teks

```
let painted = rich.color("Selesai", "bold_green")
print(rich.visible_len(painted))                 # 7; byte ANSI tidak dihitung
print(rich.strip_ansi(painted))                  # Selesai
print(rich.truncate(painted, 5))                 # "Se..." dengan warna aman
print(rich.align("C+", 8, "center", "."))        # ...C+...
```

- `visible_len(text)` dan `align(...)` mengabaikan ANSI CSI.
- `strip_ansi(text)` membuang CSI (warna/kursor), bukan OSC hyperlinks.
- `truncate(text, width[, suffix])` memakai byte tampak; suffix default `...`.
  Sequence warna tidak dipotong di tengah dan warna yang dibuka ditutup sebelum suffix.
- `align(text, width, mode[, pad])`: `mode` adalah `left`, `right`, atau `center`;
  `pad` harus satu byte, selain itu spasi dipakai.
- Ukuran tetap byte C+, bukan jumlah kolom grapheme Unicode. Gunakan ASCII untuk alignment.

---

## 5. `rule(title, width, style)`

Garis horizontal dengan judul di tengah.

```
print(rich.rule("Judul", 40, "cyan"))
# ───────────── Judul ─────────────

print(rich.rule("", 40, "gray"))       # garis polos tanpa judul
```

- Judul ditulis tebal (`bold_<style>`).
- Jika lebar terlalu sempit (sisa < 4), hanya judul yang dicetak.

---

## 6. Panel

```
print(rich.panel("Info", ["Baris 1", "Baris 2"], "green"))
```

```
╭──── Info ────╮
│ Baris 1      │
│ Baris 2      │
╰──────────────╯
```

```
print(rich.ascii_panel("Info", ["Baris 1", "Baris 2"], "green"))
```

```
+---- Info ----+
| Baris 1      |
| Baris 2      |
+--------------+
```

- `title = ""` atau `nil` → tanpa judul.
- `lines` adalah **list string**.
- Lebar panel mengikuti baris terpanjang (atau judul jika lebih panjang).
- Judul diletakkan di tengah.

---

## 7. Tabel

### Unicode: `table(title, header, rows, style)`

```
print(rich.table("Siswa", ["ID", "Nama", "Nilai"],
  [[1, "Andi", 90],
   [2, "Siti", 85]], "cyan"))
```

- Header tebal dengan garis tebal (`┏━┳━┓`, `┡━╇━┩`), baris data dengan garis tipis.
- `title = ""` → tanpa judul (judul dicetak miring & di tengah).

### ASCII: `ascii_table(header, rows, style)`

```
print(rich.ascii_table(["ID", "Nama"], [[1, "Andi"], [2, "Siti"]], "yellow"))
```

```
+----+------+
| ID | Nama |
+----+------+
|  1 | Andi |
|  2 | Siti |
+----+------+
```

- **Tidak ada parameter judul.**
- Header diratakan **tengah**.

### Aturan perataan

| Hal | Perilaku |
|---|---|
| Sel bertipe `number` / `float` | Rata **kanan** |
| Sel lainnya | Rata **kiri** |
| Sel `nil` | Dikosongkan |
| Header (`table`) | Rata kanan jika nilai **baris pertama** kolom itu angka, selain itu kiri |

> `rows` adalah list of list. Jumlah kolom ditentukan oleh `header`.

---

## 8. Progress Bar

### Unicode

```
print(rich.progress_bar("Downloading...", 50, 100, 20, "green"))
# Downloading... ━━━━━━━━━━━━━━━━━━━━  50%
```

(bagian terisi berwarna `style`, sisanya `gray`)

### ASCII

```
print(rich.ascii_progress(25, 100, 20, "green"))
# [#####---------------]  25%
```

**Catatan:**

- `current` di-*clamp* ke rentang `0..total`.
- `total = 0` → 0%.
- Persen = `current * 100 / total` (pembagian bulat).

### Animasi di tempat

```
import "rich"
import "time"

for k in range(0, 21) {
  time.sleep_ms(100)
  let line = rich.progress_bar("Downloading...", k, 20, 20, "green")
  if k > 0 { line = rich.clear_line() + line }
  print(line)
}
```

`clear_line()` = `ESC[1A` (naik satu baris) + `ESC[2K` (hapus baris).

> Iterasi pertama (`k == 0`) tidak diberi `clear_line()` supaya baris sebelumnya tidak ikut terhapus. Di layar sempit kecilkan `width`, karena baris yang membungkus membuat `clear_line()` menimpa baris yang salah.

### Spinner & tree

```
print(rich.spinner(0, "cyan"))                 # ⠋
print(rich.ascii_spinner(1, "yellow"))          # /
print(rich.tree(["src", "lib", "README.md"]))
```

```
├── src
├── lib
└── README.md
```

`spinner(frame)` dan `ascii_spinner(frame)` mengembalikan satu frame; panggil
berulang kali untuk animasi. `tree(items)` / `ascii_tree(items)` membuat daftar
satu tingkat, bukan struktur rekursif.

---

## 9. `elapsed(seconds)`

```
print(rich.elapsed(2))      # 0:00:02
print(rich.elapsed(75))     # 0:01:15
print(rich.elapsed(3725))   # 1:02:05
```

- Input di-`int()` dulu.
- Format: `jam:menit:detik` (menit & detik 2 digit).

---

## 10. `syntax(code)`

Highlighter sederhana dengan **nomor baris**.

```
print(rich.syntax("fn greet(name) {\n  return \"Hai \" + name\n}"))
```

| Elemen | Warna |
|---|---|
| Komentar (`# ...`) | gray |
| String (`"..."`, `'...'`, termasuk multi-baris) | yellow |
| Angka integer, desimal, eksponen | cyan |
| Keyword C+ v0.4 | bold_magenta |
| Nama fungsi setelah `fn` (termasuk `async fn`) | bold_green |
| Builtin | blue |
| Nomor baris | dim |

- Baris dipisah dengan `\n`.
- `\n` di akhir kode diabaikan.
- **Keyword dikenali:** `let if else while for in fn async await import return try catch break continue and or not true false nil`.
- **Builtin dikenali:** `print input int str type len substr range push keys chr spawn argc arg`.
- Penyorot bersifat ringan, bukan parser; isi string (termasuk interpolasi) tetap diwarnai sebagai string.

---

## 11. `bullets(items)` & Pesan Status

```
print(rich.bullets(["Apel", "Jeruk", "Mangga"]))
# * Apel
# * Jeruk
# * Mangga
```

```
print(rich.success("Berhasil disimpan"))   # [OK] Berhasil disimpan        (hijau tebal)
print(rich.error("File tidak ada"))        # [ERROR] File tidak ada        (merah tebal)
print(rich.warning("Disk hampir penuh"))   # [WARNING] Disk hampir penuh   (kuning tebal)
print(rich.info("Memulai proses"))         # [INFO] Memulai proses         (cyan tebal)
```

---

## 12. Contoh Lengkap

```
import "rich"

print(rich.rule("Laporan", 50, "cyan"))
print("")

print(rich.table("Penjualan", ["Produk", "Qty", "Harga"],
  [["Pensil", 10, 2500],
   ["Buku", 5, 12000]], "green"))
print("")

print(rich.panel("Ringkasan", [
  "Total item : 15",
  rich.color("Status      : OK", "green")
], "yellow"))
print("")

print(rich.progress_bar("Upload", 70, 100, 25, "blue"))
print(rich.success("Selesai"))
```

---

## 13. Tips & Jebakan

- Pakai `print(...)` untuk menampilkan hasil; `visible_len(...)` mengembalikan angka.
- Gunakan **ASCII** untuk isi sel/baris (perhitungan lebar per byte, karakter non-ASCII akan merusak perataan).
- Warna di dalam sel/baris **boleh**: ANSI CSI dihitung sebagai nol byte tampak.
- Di C+, `/` pada dua integer menghasilkan integer (dibulatkan ke arah nol): `7 / 2` = `3`. Library ini mengandalkannya untuk persen dan padding, jadi kirim `current`, `total`, dan `width` sebagai **integer**.
- `%` hanya menerima integer (dipakai di `elapsed`; input sudah di-`int()` dulu).
- Mau tanpa warna? Gunakan `style = ""`.
- Butuh output aman di terminal tua / log file → pilih varian `ascii_*`.
- 256-color/truecolor memerlukan dukungan terminal; ANSI warna dasar lebih portabel.
- `strip_ansi()` mengenali CSI, bukan OSC hyperlinks.

---

## 14. Lampiran: Hal C+ yang Memengaruhi Pemakaian `rich`

Bukan bagian dari `rich`; ini perilaku bahasa C+ (dari cheatsheet C+) yang sering terasa saat memakainya.

| Perilaku C+ | Dampak di `rich` |
|---|---|
| `len()` / `substr()` per byte | Isi tabel/panel sebaiknya ASCII; huruf beraksen atau emoji menggeser border |
| Escape `\xNN` tersedia | ESC ANSI dibuat langsung dengan `"\x1b"`; `rich` tidak perlu import `json` |
| Parameter default didukung | API dengan suffix opsional bisa dipanggil tanpa argumen opsional |
| `/` pada dua integer menghasilkan integer | Kirim `current`, `total`, `width` sebagai integer |
| Indeks array di luar batas → `nil` | Baris lebih pendek dari header aman; sel kosong |
| `type(x)` → `"number"` / `"float"` | Dipakai untuk rata kanan sel angka |
| `for item in array` tersedia | Contoh pengguna bisa mengiterasi array; implementasi tabel memakai indeks kolom |
| `arg(i)` selalu string | `int(arg(i))` bila butuh angka (kolom angka rata kanan) |
| Belum ada `export` | Helper berawalan `_` tetap terlihat, tapi jangan dipakai langsung |

**Menjalankan:**

```sh
./cplus program.cp               # jalankan file
./cplus --check program.cp       # cek sintaks saja
```

**Contoh: tabel dari argumen skrip**

```
import "rich"

if argc() == 0 {
  print(rich.warning("Pakai: cplus program.cp NAMA UMUR"))
} else {
  let umur = int(arg(1))
  print(rich.table("Data", ["Nama", "Umur"], [[arg(0), umur]], "cyan"))
}
```

**Menangkap error**

```
try {
  print(rich.table("T", ["A"], [[1]], "cyan"))
} catch e {
  print(rich.error("Gagal: ${e}"))
}
```

> Warna butuh terminal yang mendukung ANSI (termasuk Termux). C+ saat ini baru diuji di Linux.

---

## Versi 0.6.0

Menambahkan warna ANSI latar/terang, palet 256 dan truecolor, pengukuran/pembersihan
ANSI CSI, pemotongan dan perataan teks, spinner Unicode/ASCII, serta tree satu tingkat.
Highlighter diperbarui untuk keyword/builtin C+ v0.4 dan string multi-baris.
