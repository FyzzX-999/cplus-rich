# rich.cp v0.4 - rich terminal output for C+ (Unicode, ASCII, ANSI colors)
#
# Every public function RETURNS a string; show it with print(...).
# Functions starting with _ are internal helpers.
# Color codes are not counted when measuring width, so colored text
# can be used inside table cells or panel lines.
# len()/substr() work per byte: keep table/panel content ASCII.
# (Unicode border characters are safe: they are repeated, never measured.)
#
# Public API (style = color name, "" for none):
#   color(text, style)
#   rule(title, width, style)
#   panel(title, lines, style)            ascii_panel(title, lines, style)
#   table(title, header, rows, style)     ascii_table(header, rows, style)
#   progress_bar(label, current, total, width, style)
#   ascii_progress(current, total, width, style)
#   syntax(code)        elapsed(seconds)       clear_line()
#   bullets(items)      success(t) error(t) warning(t) info(t)

import "json"

# ESC comes from the JSON parser (C+ has no \x1b escape yet)
let _ESC = json.get("\"\\u001b\"", "")

let _codes = {"bold": "1", "dim": "2", "italic": "3", "underline": "4"}
let _names = ["black", "red", "green", "yellow", "blue", "magenta", "cyan", "white", "gray"]
let _nums = ["30", "31", "32", "33", "34", "35", "36", "37", "90"]
let _i = 0
while _i < len(_names) {
  _codes[_names[_i]] = _nums[_i]
  _codes["bold_" + _names[_i]] = "1;" + _nums[_i]
  _i = _i + 1
}

# lookup tables for the syntax highlighter
let _alpha = {"_": true}
let _digits = {"0": true}
let _all_letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
let _all_digits = "0123456789"
let _kw = {"def": true}
let _bi = {"print": true}
let _kw_list = ["fn", "class", "return", "let", "if", "elif", "else", "while", "for", "in", "break", "continue", "import", "from", "as", "try", "catch", "except", "finally", "with", "and", "or", "not", "true", "false", "nil", "True", "False", "None", "pass", "lambda", "raise", "is"]
let _bi_list = ["len", "str", "int", "type", "range", "input", "argc", "arg", "substr", "self"]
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

# visible length (ESC ... m sequences are skipped)
fn _vlen(s) {
  let t = str(s)
  let n = len(t)
  let count = 0
  let i = 0
  while i < n {
    if substr(t, i, 1) == _ESC {
      while i < n and substr(t, i, 1) != "m" {
        i = i + 1
      }
      i = i + 1
    } else {
      count = count + 1
      i = i + 1
    }
  }
  return count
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

fn _is_numchar(ch) {
  return _digits[ch] != nil or ch == "."
}

# syntax("def greet(name):\n    return name") ; lines separated by \n
# colors comments (#), strings, numbers, keywords and function names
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
      while j < n and substr(t, j, 1) != quote and substr(t, j, 1) != "\n" {
        if substr(t, j, 1) == "\\" and j + 1 < n and substr(t, j + 1, 1) != "\n" { j = j + 1 }
        j = j + 1
      }
      if j < n and substr(t, j, 1) == quote { j = j + 1 }
      result = result + color(substr(t, i, j - i), "yellow")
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
        if word == "def" or word == "fn" or word == "class" { expect_name = true }
      } else if _bi[word] {
        result = result + color(word, "blue")
      } else {
        result = result + word
      }
      i = j
    } else if _is_digit(c) {
      j = i
      while j < n and _is_numchar(substr(t, j, 1)) {
        j = j + 1
      }
      result = result + color(substr(t, i, j - i), "cyan")
      i = j
    } else {
      result = result + c
      i = i + 1
    }
  }
  return result
}

# ---------- bullets & status ----------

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
