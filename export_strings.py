"""导出 ViceMenu 的文案库（只读，不改源码）。

输出：文案库.md —— 按页面分组，列出 原文 / 建议中文 / 状态
用法：python export_strings.py
"""
import io
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

# 复用词表（如果 zh_menu.py 在）
try:
    from zh_menu import G as GLOSSARY
except Exception:
    GLOSSARY = {}

MENU = os.path.join(HERE, "menu", "menu.cpp")
OUT = os.path.join(HERE, "文案库.md")

PAGE_NAMES = {
    "MAIN": "主菜单", "PLAYER_P": "玩家", "WEAPONS_P": "武器", "VEHICLE_P": "车辆",
    "TELEPORT_P": "传送", "TIME_P": "时间", "WEATHER_P": "天气", "WORLD_P": "世界",
    "MISC_P": "杂项",
}


def main():
    s = io.open(MENU, encoding="utf-8").read()
    lines = s.splitlines()

    # 按 g_pages[XXX] = {"Title", { ... 切块
    blocks = []
    cur = None
    for i, ln in enumerate(lines, 1):
        m = re.search(r'g_pages\[(\w+)\]\s*=\s*\{', ln)
        if m:
            if cur:
                blocks.append(cur)
            cur = {"key": m.group(1), "start": i, "lines": [ln]}
            continue
        if cur is not None:
            cur["lines"].append(ln)
            if ln.strip().startswith("}};") or ln.strip() == "}};":
                blocks.append(cur)
                cur = None
    if cur:
        blocks.append(cur)

    out = io.open(OUT, "w", encoding="utf-8")
    out.write("# ViceMenu 文案库\n\n")
    out.write("自动从 `menu/menu.cpp` 导出。**只读，未修改任何源码。**\n\n")
    out.write("- 「建议中文」来自 `zh_menu.py` 的词表，`—` 表示尚未收集\n")
    out.write("- 内部 ID（`am_clear`、`LOADOUT_CHEAT_*` 等）不会出现在这里，它们不该翻译\n\n")

    total = 0
    missing = []
    for b in blocks:
        body = "\n".join(b["lines"])
        title = re.search(r'\{\s*"([^"]+)"', body)
        title = title.group(1) if title else b["key"]
        cn = PAGE_NAMES.get(b["key"], "?")
        labels = []
        for m in re.finditer(r'\b(?:link|action|toggle|choice|number|slider|info|label)\s*\(\s*"([^"]+)"', body):
            x = m.group(1)
            if x not in labels:
                labels.append(x)
        if not labels:
            continue
        out.write("## %s（%s）· %d 项\n\n" % (cn, title, len(labels)))
        out.write("| 原文 | 建议中文 |\n|---|---|\n")
        for x in labels:
            total += 1
            zh = GLOSSARY.get(x)
            if not zh:
                missing.append(x)
            out.write("| %s | %s |\n" % (x, zh or "—"))
        out.write("\n")

    # 页面之外的提示消息
    all_lits = re.findall(r'"((?:[^"\\]|\\.){4,80})"', s)
    shown = set()
    for b in blocks:
        for m in re.finditer(r'\b(?:link|action|toggle|choice|number|slider|info|label)\s*\(\s*"([^"]+)"', "\n".join(b["lines"])):
            shown.add(m.group(1))
    extra = []
    codeish = set("{}();=+*%[]<>&|")
    for x in all_lits:
        if x in shown or x.startswith("am_") or x.startswith("LOADOUT_") or "/" in x or "\\" in x:
            continue
        if not re.search(r"[A-Za-z]", x) or len(x) < 6:
            continue
        # 去掉代码片段：含代码标点、或以小写开头且不是词表里的
        if any(c in codeish for c in x):
            continue
        if not (x[0].isupper() or x in GLOSSARY):
            continue
        if x not in extra:
            extra.append(x)
    if extra:
        out.write("## 提示消息 / 其它文字\n\n| 原文 | 建议中文 |\n|---|---|\n")
        for x in extra:
            zh = GLOSSARY.get(x)
            if not zh:
                missing.append(x)
            out.write("| %s | %s |\n" % (x, zh or "—"))
        out.write("\n")

    out.write("---\n\n合计词条：**%d**，其中待补词表：**%d**\n" % (total + len(extra), len(missing)))
    out.close()
    print("已导出:", OUT)
    print("词条 %d，待补 %d" % (total + len(extra), len(missing)))
    if missing:
        print("\n待补词表（前 20）:")
        for x in missing[:20]:
            print("   ", x)


if __name__ == "__main__":
    main()
