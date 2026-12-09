# rich.cp v0.6.0 - rich terminal output for C+ v0.4
#
# Rendering functions return strings; visible_len() returns a byte count.
# Functions starting with _ are internal helpers.
# ANSI CSI sequences are ignored when measuring text or stripping terminal codes.
# C+ strings and len()/substr() use bytes: use ASCII in measured content to keep
# table/panel borders aligned (Unicode borders are repeated, never measured).
#
# Public API (style = color name, "" for none):
#   color(text, style)
#   color256(text, foreground, background = nil)
#   rgb(text, r, g, b [, bg_r, bg_g, bg_b]) background_rgb(text, r, g, b)
#   visible_len(text)  strip_ansi(text)  truncate(text, width, suffix = "...")
#   align(text, width, mode, pad = " ")
#   rule(title, width, style)
#   panel(title, lines, style)            ascii_panel(title, lines, style)
#   table(title, header, rows, style)     ascii_table(header, rows, style)
#   progress_bar(label, current, total, width, style)
#   ascii_progress(current, total, width, style)
#   syntax(code)        elapsed(seconds)       clear_line()
#   bullets(items)      success(t) error(t) warning(t) info(t)
#   spinner(frame, style = "")  ascii_spinner(frame, style = "")
#   tree(items, style = "")      ascii_tree(items, style = "")

# C+ v0.4 supports hex byte escapes directly.
let _ESC = "\x1b"

let _codes = {"bold": "1", "dim": "2", "italic": "3", "underline": "4"}
let _names = ["black", "red", "green", "yellow", "blue", "magenta", "cyan", "white", "gray"]
let _nums = ["30", "31", "32", "33", "34", "35", "36", "37", "90"]
let _bg_nums = ["40", "41", "42", "43", "44", "45", "46", "47", "100"]
let _i = 0
while _i < len(_names) {
  _codes[_names[_i]] = _nums[_i]
  _codes["bold_" + _names[_i]] = "1;" + _nums[_i]
  _codes["on_" + _names[_i]] = _bg_nums[_i]
  _codes["bold_on_" + _names[_i]] = "1;" + _bg_nums[_i]
  _i = _i + 1
}

let _bright_names = ["black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"]
let _bright_nums = ["90", "91", "92", "93", "94", "95", "96", "97"]
let _bright_bg_nums = ["100", "101", "102", "103", "104", "105", "106", "107"]
_i = 0
while _i < len(_bright_names) {
  _codes["bright_" + _bright_names[_i]] = _bright_nums[_i]
  _codes["bold_bright_" + _bright_names[_i]] = "1;" + _bright_nums[_i]
  _codes["on_bright_" + _bright_names[_i]] = _bright_bg_nums[_i]
  _codes["bold_on_bright_" + _bright_names[_i]] = "1;" + _bright_bg_nums[_i]
  _i = _i + 1
}

# Final bytes for ANSI CSI sequences, used by visible_len()/strip_ansi().
let _csi_final_chars = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"
let _csi_finals = {}
_i = 0
while _i < len(_csi_final_chars) {
  _csi_finals[substr(_csi_final_chars, _i, 1)] = true
  _i = _i + 1
}

# lookup tables for the syntax highlighter
let _alpha = {"_": true}
let _digits = {"0": true}
let _all_letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
let _all_digits = "0123456789"
let _kw = {}
let _bi = {}
let _kw_list = ["let", "if", "else", "while", "for", "in", "fn", "async", "await", "import", "return", "try", "catch", "break", "continue", "and", "or", "not", "true", "false", "nil"]
let _bi_list = ["print", "input", "int", "str", "type", "len", "substr", "range", "push", "keys", "chr", "spawn", "argc", "arg"]
let _k = 0
while _k < len(_all_letters) {
  _alpha[substr(_all_letters, _k, 1)] = true
  _k = _k + 1
}
_k = 0
while _k < len(_all_digits) {
  _digits[substr(_all_digits, _k, 1)] = true
  _k = _k + 1
}
_k = 0
while _k < len(_kw_list) {
  _kw[_kw_list[_k]] = true
  _k = _k + 1
}
_k = 0
while _k < len(_bi_list) {
  _bi[_bi_list[_k]] = true
  _k = _k + 1
}

# color("text", "red")
# names: black red green yellow blue magenta cyan white gray
# prefix bold_ (e.g. "bold_red") or use: bold dim italic underline
# empty/unknown name -> text unchanged
fn color(text, name) {
  let t = str(text)
  if name == nil or name == "" { return t }
  let code = _codes[name]
  if code == nil { return t }
  return _ESC + "[" + code + "m" + t + _ESC + "[0m"
}

fn _valid_color_component(n) {
  return type(n) == "number" and n >= 0 and n <= 255
}

# 256-color foreground and optional background (integer palette indices 0..255).
fn color256(text, foreground, background = nil) {
  let t = str(text)
  if not _valid_color_component(foreground) { return t }
  if background != nil and not _valid_color_component(background) { return t }
  let code = "38;5;" + str(foreground)
  if background != nil { code = code + ";48;5;" + str(background) }
  return _ESC + "[" + code + "m" + t + _ESC + "[0m"
}

fn background256(text, background) {
  let t = str(text)
  if not _valid_color_component(background) { return t }
  return _ESC + "[48;5;" + str(background) + "m" + t + _ESC + "[0m"
}

# Truecolor RGB foreground with an optional RGB background.
fn rgb(text, red, green, blue, bg_red = nil, bg_green = nil, bg_blue = nil) {
  let t = str(text)
  if not _valid_color_component(red) or not _valid_color_component(green) or not _valid_color_component(blue) {
    return t
  }
  let has_background = bg_red != nil or bg_green != nil or bg_blue != nil
  if has_background {
    if bg_red == nil or bg_green == nil or bg_blue == nil { return t }
    if not _valid_color_component(bg_red) or not _valid_color_component(bg_green) or not _valid_color_component(bg_blue) {
      return t
    }
  }
  let code = "38;2;" + str(red) + ";" + str(green) + ";" + str(blue)
  if has_background {
    code = code + ";48;2;" + str(bg_red) + ";" + str(bg_green) + ";" + str(bg_blue)
  }
  return _ESC + "[" + code + "m" + t + _ESC + "[0m"
}

fn background_rgb(text, red, green, blue) {
  let t = str(text)
  if not _valid_color_component(red) or not _valid_color_component(green) or not _valid_color_component(blue) {
    return t
  }
  return _ESC + "[48;2;" + str(red) + ";" + str(green) + ";" + str(blue) + "m" + t + _ESC + "[0m"
}

fn _csi_end(s, start, n) {
  if start + 1 >= n or substr(s, start + 1, 1) != "[" { return start }
  let i = start + 2
  while i < n and _csi_finals[substr(s, i, 1)] == nil {
    i = i + 1
  }
  if i < n { return i + 1 }
  return n
}

# Visible byte length; ANSI CSI control sequences are skipped.
fn visible_len(s) {
  let t = str(s)
  let n = len(t)
  let count = 0
  let i = 0
  while i < n {
    if substr(t, i, 1) == _ESC {
      let end = _csi_end(t, i, n)
      if end > i {
        i = end
      } else {
        count = count + 1
        i = i + 1
      }
    } else {
      count = count + 1
      i = i + 1
    }
  }
  return count
}

fn _vlen(s) {
  return visible_len(s)
}

fn strip_ansi(s) {
  let t = str(s)
  let result = ""
  let n = len(t)
  let i = 0
  let end = 0
  while i < n {
    if substr(t, i, 1) == _ESC {
      end = _csi_end(t, i, n)
      if end > i {
        i = end
      } else {
        result = result + substr(t, i, 1)
        i = i + 1
      }
    } else {
      result = result + substr(t, i, 1)
      i = i + 1
    }
  }
  return result
}

fn _bold(style) {
  if style == nil or style == "" { return "" }
  return "bold_" + style
}

fn _repeat(s, n) {
  let result = ""
  let i = 0
  while i < n {
    result = result + s
    i = i + 1
  }
  return result
}

fn _left(s, width) {
  let t = str(s)
  let gap = width - _vlen(t)
  if gap <= 0 { return t }
  return t + _repeat(" ", gap)
}

fn _right(s, width) {
  let t = str(s)
  let gap = width - _vlen(t)
  if gap <= 0 { return t }
  return _repeat(" ", gap) + t
}

fn _center(s, width) {
  let t = str(s)
  let gap = width - _vlen(t)
  if gap <= 0 { return t }
  let before = gap / 2
  return _repeat(" ", before) + t + _repeat(" ", gap - before)
}

fn align(text, width, mode, pad = " ") {
  let t = str(text)
  let p = str(pad)
  if _vlen(p) != 1 { p = " " }
  let gap = width - _vlen(t)
  if gap <= 0 { return t }
  if mode == "left" { return t + _repeat(p, gap) }
  if mode == "right" { return _repeat(p, gap) + t }
  if mode == "center" {
    let before = gap / 2
    return _repeat(p, before) + t + _repeat(p, gap - before)
  }
  return t
}

fn _take_visible(text, width) {
  let t = str(text)
  let result = ""
  let n = len(t)
  let i = 0
  let count = 0
  let end = 0
  if width <= 0 { return result }
  while i < n and count < width {
    if substr(t, i, 1) == _ESC {
      end = _csi_end(t, i, n)
      if end > i {
        result = result + substr(t, i, end - i)
        i = end
      } else {
        result = result + substr(t, i, 1)
        i = i + 1
        count = count + 1
      }
    } else {
      result = result + substr(t, i, 1)
      i = i + 1
      count = count + 1
    }
  }
  return result
}

fn _reset_if_styled(text) {
  let t = str(text)
  if len(t) > visible_len(t) { return t + _ESC + "[0m" }
  return t
}

fn truncate(text, width, suffix = "...") {
  let t = str(text)
  if width <= 0 { return "" }
  if visible_len(t) <= width { return t }
  let tail = str(suffix)
  let tail_width = visible_len(tail)
  if tail_width > width { return _reset_if_styled(_take_visible(tail, width)) }
  let head = _take_visible(t, width - tail_width)
  return _reset_if_styled(head) + tail
}

# ---------- rule ----------

# rule("Title", 40, "cyan") -> ───────── Title ─────────
fn rule(title, width, style) {
  if title == nil or title == "" { return color(_repeat("─", width), style) }
  let label = " " + str(title) + " "
  let gap = width - _vlen(label)
  if gap < 4 { return color(label, _bold(style)) }
  let before = gap / 2
  return color(_repeat("─", before), style) + color(label, _bold(style)) + color(_repeat("─", gap - before), style)
}

# ---------- panel ----------

# panel("Title", ["line 1", "line 2"], "green"); title "" = no title
# rounded Unicode corners, centered title
fn panel(title, lines, style) {
  let inner_text = 0
  let n = 0
  let i = 0
  while i < len(lines) {
    n = _vlen(lines[i])
    if n > inner_text { inner_text = n }
    i = i + 1
  }

  let label = ""
  if title != nil and title != "" {
    label = " " + str(title) + " "
    if _vlen(label) > inner_text { inner_text = _vlen(label) }
  }

  let inner = inner_text + 2
  let gap = 0
  let before = 0
  let top = ""
  if label == "" {
    top = color("╭" + _repeat("─", inner) + "╮", style)
  } else {
    gap = inner - _vlen(label)
    before = gap / 2
    top = color("╭" + _repeat("─", before), style) + color(label, _bold(style)) + color(_repeat("─", gap - before) + "╮", style)
  }

  let bar = color("│", style)
  let result = top
  i = 0
  while i < len(lines) {
    result = result + "\n" + bar + " " + _left(lines[i], inner_text) + " " + bar
    i = i + 1
  }
  return result + "\n" + color("╰" + _repeat("─", inner) + "╯", style)
}

# same as panel, but plain ASCII borders (+-|)
fn ascii_panel(title, lines, style) {
  let inner_text = 0
  let n = 0
  let i = 0
  while i < len(lines) {
    n = _vlen(lines[i])
    if n > inner_text { inner_text = n }
    i = i + 1
  }

  let label = ""
  if title != nil and title != "" {
    label = " " + str(title) + " "
    if _vlen(label) > inner_text { inner_text = _vlen(label) }
  }

  let inner = inner_text + 2
  let top = ""
  if label == "" {
    top = color("+" + _repeat("-", inner) + "+", style)
  } else {
    top = color("+-", style) + color(label, _bold(style)) + color(_repeat("-", inner - 2 - _vlen(label)) + "+", style)
  }

  let bar = color("|", style)
  let result = top
  i = 0
  while i < len(lines) {
    result = result + "\n" + bar + " " + _left(lines[i], inner_text) + " " + bar
    i = i + 1
  }
  return result + "\n" + color("+" + _repeat("-", inner) + "+", style)
}

# ---------- table ----------

fn _col_width(header, rows, j) {
  let w = _vlen(header[j])
  let n = 0
  let v = nil
  let row = nil
  let i = 0
  while i < len(rows) {
    row = rows[i]
    v = row[j]
    if v != nil {
      n = _vlen(v)
      if n > w { w = n }
    }
    i = i + 1
  }
  return w
}

fn _total_width(header, rows) {
  let total = len(header) + 1
  let j = 0
  while j < len(header) {
    total = total + _col_width(header, rows, j) + 2
    j = j + 1
  }
  return total
}

# numbers are right-aligned, everything else left-aligned
fn _cell(row, j, width) {
  let v = row[j]
  if v == nil { return _left("", width) }
  let t = type(v)
  if t == "number" or t == "float" { return _right(v, width) }
  return _left(v, width)
}

# a column counts as numeric when its first row value is a number
fn _numeric_col(rows, j) {
  if len(rows) == 0 { return false }
  let row = rows[0]
  let t = type(row[j])
  return t == "number" or t == "float"
}

# border line: first + (fill x column width) joined by "mid" + last
fn _border(header, rows, first, fill, mid, last, style) {
  let g = first
  let j = 0
  while j < len(header) {
    g = g + _repeat(fill, _col_width(header, rows, j) + 2)
    if j < len(header) - 1 { g = g + mid }
    j = j + 1
  }
  return color(g + last, style)
}

# table("Title", ["ID", "Name"], [[1, "Andi"], [2, "Siti"]], "cyan")
# bold header with heavy lines, thin lines for rows; title "" = no title
fn table(title, header, rows, style) {
  let top = _border(header, rows, "┏", "━", "┳", "┓", style)
  let sep = _border(header, rows, "┡", "━", "╇", "┩", style)
  let bottom = _border(header, rows, "└", "─", "┴", "┘", style)
  let bar_h = color("┃", style)
  let bar = color("│", style)
  let head_style = "bold"
  if style != nil and style != "" { head_style = "bold_" + style }

  let result = ""
  if title != nil and title != "" {
    result = _center(color(title, "italic"), _total_width(header, rows)) + "\n"
  }

  let head_row = bar_h
  let width = 0
  let cell = ""
  let j = 0
  while j < len(header) {
    width = _col_width(header, rows, j)
    cell = color(header[j], head_style)
    if _numeric_col(rows, j) { cell = _right(cell, width) } else { cell = _left(cell, width) }
    head_row = head_row + " " + cell + " " + bar_h
    j = j + 1
  }

  result = result + top + "\n" + head_row + "\n" + sep
  let row = nil
  let text = ""
  let i = 0
  while i < len(rows) {
    row = rows[i]
    text = bar
    j = 0
    while j < len(header) {
      width = _col_width(header, rows, j)
      text = text + " " + _cell(row, j, width) + " " + bar
      j = j + 1
    }
    result = result + "\n" + text
    i = i + 1
  }
  return result + "\n" + bottom
}

fn _ascii_border(header, rows, style) {
  let g = "+"
  let j = 0
  while j < len(header) {
    g = g + _repeat("-", _col_width(header, rows, j) + 2) + "+"
    j = j + 1
  }
  return color(g, style)
}

# same as table, but plain ASCII borders and no title
fn ascii_table(header, rows, style) {
  let border = _ascii_border(header, rows, style)
  let bar = color("|", style)
  let head_row = bar
  let width = 0
  let j = 0
  while j < len(header) {
    width = _col_width(header, rows, j)
    head_row = head_row + " " + _center(color(header[j], _bold(style)), width) + " " + bar
    j = j + 1
  }

  let result = border + "\n" + head_row + "\n" + border
  let row = nil
  let text = ""
  let i = 0
  while i < len(rows) {
    row = rows[i]
    text = bar
    j = 0
    while j < len(header) {
      width = _col_width(header, rows, j)
      text = text + " " + _cell(row, j, width) + " " + bar
      j = j + 1
    }
    result = result + "\n" + text
    i = i + 1
  }
  return result + "\n" + border
}

# ---------- progress ----------

# progress_bar("Downloading...", 50, 100, 20, "green") -> Downloading... ━━━━━━━━━━━━━━━━━━━━  50%
fn progress_bar(label, current, total, width, style) {
  let s = current
  if s < 0 { s = 0 }
  if s > total { s = total }
  let filled = 0
  let percent = 0
  if total > 0 {
    filled = s * width / total
    percent = s * 100 / total
  }
  return str(label) + " " + color(_repeat("━", filled), style) + color(_repeat("━", width - filled), "gray") + " " + _right(percent, 3) + "%"
}

# ascii_progress(25, 100, 20, "green") -> [#####---------------]  25%
fn ascii_progress(current, total, width, style) {
  let s = current
  if s < 0 { s = 0 }
  if s > total { s = total }
  let filled = 0
  let percent = 0
  if total > 0 {
    filled = s * width / total
    percent = s * 100 / total
  }
  return "[" + color(_repeat("#", filled), style) + _repeat("-", width - filled) + "] " + _right(percent, 3) + "%"
}

fn _two(n) {
  if n < 10 { return "0" + str(n) }
  return str(n)
}

# elapsed(2) -> 0:00:02
fn elapsed(seconds) {
  let d = int(seconds)
  let hours = d / 3600
  let minutes = d % 3600 / 60
  let secs = d % 60
  return str(hours) + ":" + _two(minutes) + ":" + _two(secs)
}

# prefix that overwrites the previous line (in-place animation):
# print(clear_line() + progress_bar(...))
fn clear_line() {
  return _ESC + "[1A" + _ESC + "[2K"
}

# ---------- syntax (simple highlighter with line numbers) ----------

fn _is_letter(ch) {
  return _alpha[ch] != nil
}

fn _is_alnum(ch) {
  return _alpha[ch] != nil or _digits[ch] != nil
}

fn _is_digit(ch) {
  return _digits[ch] != nil
}

fn _has_name_after(s, i, n) {
  while i < n and (substr(s, i, 1) == " " or substr(s, i, 1) == "\t" or substr(s, i, 1) == "\r") {
    i = i + 1
  }
  if i >= n { return false }
  return _is_letter(substr(s, i, 1))
}

fn _number_end(s, start, n) {
  let j = start
  while j < n and _is_digit(substr(s, j, 1)) {
    j = j + 1
  }

  if j + 1 < n and substr(s, j, 1) == "." and _is_digit(substr(s, j + 1, 1)) {
    j = j + 1
    while j < n and _is_digit(substr(s, j, 1)) {
      j = j + 1
    }
  }

  if j < n and (substr(s, j, 1) == "e" or substr(s, j, 1) == "E") {
    let exponent = j + 1
    if exponent < n and (substr(s, exponent, 1) == "+" or substr(s, exponent, 1) == "-") {
      exponent = exponent + 1
    }
    if exponent < n and _is_digit(substr(s, exponent, 1)) {
      j = exponent + 1
      while j < n and _is_digit(substr(s, j, 1)) {
        j = j + 1
      }
    }
  }
  return j
}

# syntax("fn greet(name) {\n  return name\n}") ; lines separated by \n
# colors comments (#), single/multi-line strings, numbers, C+ keywords and builtins
fn syntax(code) {
  let t = str(code)
  let n = len(t)
  if n > 0 and substr(t, n - 1, 1) == "\n" { n = n - 1 }

  let line_count = 1
  let i = 0
  while i < n {
    if substr(t, i, 1) == "\n" { line_count = line_count + 1 }
    i = i + 1
  }
  let num_width = len(str(line_count))

  let line_no = 1
  let result = "  " + color(_right(line_no, num_width), "dim") + " "
  let c = ""
  let word = ""
  let quote = ""
  let j = 0
  let expect_name = false
  i = 0
  while i < n {
    c = substr(t, i, 1)
    if c == "\n" {
      line_no = line_no + 1
      result = result + "\n" + "  " + color(_right(line_no, num_width), "dim") + " "
      i = i + 1
    } else if c == "#" {
      j = i
      while j < n and substr(t, j, 1) != "\n" {
        j = j + 1
      }
      result = result + color(substr(t, i, j - i), "gray")
      i = j
    } else if c == "\"" or c == "'" {
      quote = c
      j = i + 1
      while j < n and substr(t, j, 1) != quote {
        if substr(t, j, 1) == "\\" and j + 1 < n {
          j = j + 2
        } else {
          j = j + 1
        }
      }
      if j < n and substr(t, j, 1) == quote { j = j + 1 }

      let segment = i
      let k = i
      while k < j {
        if substr(t, k, 1) == "\n" {
          result = result + color(substr(t, segment, k - segment + 1), "yellow")
          line_no = line_no + 1
          result = result + "  " + color(_right(line_no, num_width), "dim") + " "
          k = k + 1
          segment = k
        } else {
          k = k + 1
        }
      }
      result = result + color(substr(t, segment, j - segment), "yellow")
      i = j
    } else if _is_letter(c) {
      j = i
      while j < n and _is_alnum(substr(t, j, 1)) {
        j = j + 1
      }
      word = substr(t, i, j - i)
      if expect_name {
        result = result + color(word, "bold_green")
        expect_name = false
      } else if _kw[word] {
        result = result + color(word, "bold_magenta")
        if word == "fn" { expect_name = _has_name_after(t, j, n) }
      } else if _bi[word] {
        result = result + color(word, "blue")
      } else {
        result = result + word
      }
      i = j
    } else if _is_digit(c) {
      j = _number_end(t, i, n)
      result = result + color(substr(t, i, j - i), "cyan")
      i = j
    } else {
      result = result + c
      i = i + 1
    }
  }
  return result
}

# ---------- spinners, trees, bullets & status ----------

fn spinner(frame, style = "") {
  let frames = ["⠋", "⠙", "⠹", "⠸", "⠼", "⠴", "⠦", "⠧", "⠇", "⠏"]
  let index = int(frame) % len(frames)
  if index < 0 { index = index + len(frames) }
  return color(frames[index], style)
}

fn ascii_spinner(frame, style = "") {
  let frames = ["|", "/", "-", "\\"]
  let index = int(frame) % len(frames)
  if index < 0 { index = index + len(frames) }
  return color(frames[index], style)
}

# Flat tree/list connectors (items are stringified and not recursively expanded).
fn tree(items, style = "") {
  let result = ""
  let i = 0
  while i < len(items) {
    if i > 0 { result = result + "\n" }
    if i == len(items) - 1 {
      result = result + color("└── ", style)
    } else {
      result = result + color("├── ", style)
    }
    result = result + str(items[i])
    i = i + 1
  }
  return result
}

fn ascii_tree(items, style = "") {
  let result = ""
  let i = 0
  while i < len(items) {
    if i > 0 { result = result + "\n" }
    if i == len(items) - 1 {
      result = result + color("\\-- ", style)
    } else {
      result = result + color("|-- ", style)
    }
    result = result + str(items[i])
    i = i + 1
  }
  return result
}

# bullets(["a", "b"]) -> lines starting with "* "
fn bullets(items) {
  let result = ""
  let i = 0
  while i < len(items) {
    if i > 0 { result = result + "\n" }
    result = result + "* " + str(items[i])
    i = i + 1
  }
  return result
}

fn success(text) {
  return color("[OK]", "bold_green") + " " + str(text)
}

fn error(text) {
  return color("[ERROR]", "bold_red") + " " + str(text)
}

fn warning(text) {
  return color("[WARNING]", "bold_yellow") + " " + str(text)
}

fn info(text) {
  return color("[INFO]", "bold_cyan") + " " + str(text)
}
