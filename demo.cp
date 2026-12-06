import "rich"
import "time"

print(rich.rule("Rich for C+", 40, "cyan"))
print("")

print(rich.panel("System Info", ["Server Status: " + rich.color("ONLINE", "bold_green"), "Uptime: 99.98%"], "cyan"))
print("")

print(rich.table("User List", ["ID", "Name", "Role"], [[1, "Andi Pratama", "Admin"], [2, "Siti Aminah", "Editor"], [3, "Budi Santoso", "Viewer"]], "cyan"))
print("")

print("Syntax Highlighting:")
print(rich.syntax("def greet(name):\n    return f\"Hello, {name}!\""))
print("")

print(rich.success("Build finished"))
print(rich.info("Loading modules"))
print(rich.warning("Disk almost full"))
print(rich.error("Connection refused"))
print("")

print("Processing data:")
let start = time.clock()
let seconds = 0
let line = ""
for k in range(0, 21) {
  time.sleep_ms(100)
  seconds = (time.clock() - start) / 1000
  line = rich.progress_bar("Downloading...", k, 20, 20, "green") + " " + rich.elapsed(seconds)
  if k > 0 { line = rich.clear_line() + line }
  print(line)
}
print("Done! ✅")
