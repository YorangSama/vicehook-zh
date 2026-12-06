"""把 ViceMenu 的英文原版改造成 i18n 版（英文保留 + 中文可选）。

输入：menu/menu.cpp.orig-en（官方英文原版）
输出：menu/menu.cpp（覆盖）

改动：
1. 插入 tr() / 语言状态 / 中英对照表 / 系统语言探测
2. 把界面文字字面量包成 tr("...")
3. 数组里的英文名在使用处经 trNames()/tr() 转换
4. 杂项页加「Language / 语言」开关，切换后重建菜单
"""
import io
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from zh_menu import G as ZH          # 英文 -> 中文

SRC = os.path.join(HERE, "menu", "menu.cpp.orig-en")
DST = os.path.join(HERE, "menu", "menu.cpp")

# 数组内容不在这里包 tr()，改在使用处转换
ARRAY_LINE = re.compile(r'^\s*const char\* k\w+\[\]\s*=')


def cstr(s):
    """转成 C 字符串字面量（只转义引号和反斜杠）。"""
    return s.replace("\\", "\\\\").replace('"', '\\"')


def table_text():
    rows = []
    for en in sorted(ZH, key=lambda x: x.lower()):
        rows.append('    {"%s", "%s"},' % (cstr(en), cstr(ZH[en])))
    return "\n".join(rows)


I18N_BLOCK = '''
// ---------------------------------------------------------------------------
// Wording of the menu. English is the source text; zh-CN is looked up here.
// Picked from the system UI language at start; switchable in Misc.
// ---------------------------------------------------------------------------
namespace {

struct TrEntry {
    const char* en;
    const char* zh;
};

const TrEntry kTr[] = {
%(table)s
};

}  // namespace

int g_lang = 0;  // 0 = English, 1 = 简体中文

namespace {

bool systemIsChinese() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE;
}

}  // namespace

const char* tr(const char* en) {
    if (g_lang == 1 && en) {
        for (const TrEntry& t : kTr)
            if (std::strcmp(t.en, en) == 0) return t.zh;
    }
    return en;
}

// The same for a list of English names (option lists).
std::vector<std::string> trNames(const char* const* a, size_t n) {
    std::vector<std::string> o;
    o.reserve(n);
    for (size_t i = 0; i < n; i++) o.push_back(tr(a[i]));
    return o;
}
'''


def main():
    src = io.open(SRC, encoding="utf-8").read()

    # 1) 补 <cstring>（strcmp）
    if "#include <cstring>" not in src:
        src = src.replace("#include <cmath>", "#include <cmath>\n#include <cstring>", 1)

    # 2) 先逐行把界面字面量包成 tr(...)，跳过数组定义
    #    （必须在插入对照表之前做，否则表里的英文也会被包住）
    out = []
    n_wrap = 0
    for line in src.splitlines():
        if ARRAY_LINE.match(line):
            out.append(line)
            continue
        new = line
        for en in ZH:
            lit = '"%s"' % cstr(en)
            if lit in new:
                n_wrap += new.count(lit)
                new = new.replace(lit, 'tr(%s)' % lit)
        out.append(new)
    src = "\n".join(out)

    # 3) 插 i18n 块（此时表里的英文还是裸字面量）
    anchor = '#include "../sdk/inc/natives.h"\n'
    if anchor not in src:
        raise SystemExit("找不到 include 锚点")
    src = src.replace(anchor, anchor + I18N_BLOCK % {"table": table_text()}, 1)

    # 4) 数组使用处转换
    for arr, n in (("kWeatherNames", 11), ("kLoadoutNames", 4)):
        src = src.replace("names(%s, %d)" % (arr, n), "trNames(%s, %d)" % (arr, n))
    src = src.replace("kWeatherNames[S.weather]", "tr(kWeatherNames[S.weather])")
    src = src.replace("kLoadoutNames[g_loadout]", "tr(kLoadoutNames[g_loadout])")

    # 5) 启动时按系统语言选择
    src = src.replace("\n    build();", "\n    g_lang = systemIsChinese() ? 1 : 0;\n    build();", 1)

    # 6) 杂项页加语言开关：插到 MISC 页结尾之后
    idx = src.find("g_pages[MISC_P]")
    if idx < 0:
        raise SystemExit("找不到 MISC 页")
    end = src.find("}};", idx)
    if end < 0:
        raise SystemExit("找不到 MISC 页结尾")
    end += len("}};")
    insert = ('\n    g_pages[MISC_P].items.push_back(\n'
              '        choice("Language", &g_lang, {"English", "简体中文"}, [](int) { build(); }));')
    src = src[:end] + insert + src[end:]

    # 语言项本身也要能翻译
    if '"Language": "语言"' not in src and '"Language"' in src:
        pass  # 表里已有（zh_menu.py 的 G 含 Language）

    io.open(DST, "w", encoding="utf-8", newline="\n").write(src)
    print("已生成 i18n 版:", DST)
    print("包裹字面量:", n_wrap, "处")
    print("对照表:", len(ZH), "条")


if __name__ == "__main__":
    main()
