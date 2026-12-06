"""把 ViceMenu 的界面文字换成中文。

只替换「完整的字符串字面量」（前后带引号），所以 "Heavy" 不会误伤 "Heavy fog"，
天气/武器套装的内部 ID（am_clear、LOADOUT_CHEAT_* 等）也不会被碰。
"""
import io
import os
import re
import sys

G = {
    # 页面标题
    "Player": "玩家", "Weapons": "武器", "Vehicle": "车辆", "Teleport": "传送",
    "Time": "时间", "Weather": "天气", "World": "世界", "Misc": "杂项",
    # 玩家
    "God mode": "无敌模式",
    "Heal and restore vitals": "恢复生命值与状态",
    "Never wanted": "永不被通缉",
    "Clear wanted level": "清除通缉等级",
    "Wanted level to set": "目标通缉等级",
    "Set wanted level": "设置通缉等级",
    "Police ignore you": "警察无视你",
    "Everyone ignores you": "所有人无视你",
    "No ragdoll": "禁用布娃娃效果",
    "Invisible": "隐身",
    "Unlimited stamina": "无限耐力",
    "Fast run": "快速奔跑",
    "Run speed": "奔跑速度",
    "Freeze in place": "固定在原地",
    "Super jump": "超级跳跃",
    "Launch up": "向上弹射",
    "Bring the other character here": "将另一位主角传送到身边",
    # 武器
    "Explosive bullets (aimed target)": "爆炸子弹（瞄准目标）",
    "One-shot kills (aimed target)": "一击必杀（瞄准目标）",
    "Infinite ammo (no reload)": "无限弹药（无需换弹）",
    "Weapon set": "武器套装",
    "Give weapon set": "获取武器套装",
    # 车辆
    "Repair and clean": "修复并清洗",
    "Indestructible": "无法摧毁",
    "Auto repair": "自动修复",
    "Engine power": "引擎功率",
    "Speed boost": "速度提升",
    "Jump": "跳跃",
    "Fix tyres": "修复轮胎",
    "Open all doors": "打开所有车门",
    "Close all doors": "关闭所有车门",
    "Lock doors": "锁车门",
    "Unlock doors": "解锁车门",
    "Lights on": "打开车灯",
    "Lights normal": "恢复正常灯光",
    "Stop": "停止车辆",
    "Flip upright": "翻正车身",
    "Engine on": "启动引擎",
    "Seatbelt (never fall off)": "安全带（防止被甩出车外）",
    "Invisible vehicle": "车辆隐身",
    "Explode": "引爆",
    # 传送
    "To map waypoint": "前往地图标记点",
    "Into the nearest vehicle": "进入最近的车辆",
    "To the other character": "前往另一位主角",
    "Forward 5 m": "前进 5 米",
    "Up 5 m": "上升 5 米",
    "Down 5 m": "下降 5 米",
    "No-clip (W/S, Space/Ctrl, Shift)": "穿墙（W/S、空格/Ctrl、Shift）",
    "Save position ": "保存坐标 ",
    "Go to position ": "前往坐标 ",
    # 时间
    "Hour +1": "时间 +1 小时",
    "Hour -1": "时间 -1 小时",
    "Morning (07:00)": "早晨（07:00）",
    "Noon (12:00)": "正午（12:00）",
    "Evening (19:00)": "傍晚（19:00）",
    "Midnight (00:00)": "午夜（00:00）",
    "Freeze clock": "冻结时间",
    "Follow PC clock": "跟随系统时间",
    "Game speed": "游戏速度",
    "Apply": "应用",
    # 天气
    "Keep this weather": "锁定天气",
    "Back to normal weather": "恢复正常天气",
    "Rain": "雨天",
    "Wind speed": "风速",
    "Sunny": "晴天",
    "Clear": "晴朗",
    "High pressure": "高气压",
    "Mixed": "多云",
    "Fog": "薄雾",
    "Heavy fog": "浓雾",
    "Heavy rain": "暴雨",
    "Thunderstorm": "雷暴",
    "Lightning": "闪电",
    "Tropical storm": "热带风暴",
    "Hurricane": "飓风",
    # 世界
    "Traffic": "交通",
    "Pedestrians": "行人",
    "No random police": "不随机生成警察",
    "No random trains": "不随机生成列车",
    "No random boats": "不随机生成船只",
    "Pedestrians flee": "行人逃离",
    "Gravity": "重力",
    "Clear the area (50 m)": "清空周围（50 米）",
    "Explosion ahead": "前方爆炸",
    # 杂项
    "Show position": "显示坐标",
    "Speedometer": "速度表",
    "Clear screen effects": "清除屏幕效果",
    "Next radio track": "下一首电台歌曲",
    "Stop camera shake": "停止镜头抖动",
    "Log position": "记录坐标",
    # 选项值
    "Normal": "正常",
    "Low": "低",
    "Very low": "很低",
    "None": "无",
    "Basic": "基础",
    "Gunslinger": "枪手",
    "Heavy": "重型",
    "Stealth": "潜行",
    # 提示消息
    "No vehicle within 50 m": "50 米内没有车辆",
    "The other character is not available": "另一位主角不可用",
    "Brought the other character": "已将另一位主角传送过来",
    "The other character is parked off the map": "另一位主角在地图范围外",
    "Not in a vehicle": "不在车内",
    "No waypoint set": "未设置地图标记点",
    "Teleported to the waypoint": "已传送至地图标记点",
    "Ground did not load: placed at the waypoint height": "地面尚未加载：已将你放置在标记点对应的高度",
    "Wanted level cleared": "通缉等级已清除",
    "Vehicle repaired": "车辆已修复",
    "Doors locked": "车门已锁",
    "Doors unlocked": "车门已解锁",
    "Saved position ": "已保存坐标 ",
    "Weather: ": "天气：",
    "Gave the ": "已获得 ",
    " set": " 套装",
    " is empty": " 是空的",
    "Position ": "坐标 ",
    "not set": "未设置",
    "Language": "语言",
    # 待补的 4 条
    "ViceMenu: ": "ViceMenu：",
    "ViceMenu": "ViceMenu",
    "VICEMENU": "VICEMENU",
    "Healed": "已恢复生命值",
}

PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "menu", "menu.cpp")


def main():
    s = io.open(PATH, encoding="utf-8").read()
    before = s
    n = 0
    for en, zh in G.items():
        old = '"%s"' % en
        if old in s:
            n += s.count(old)
            s = s.replace(old, '"%s"' % zh)
    if s != before:
        io.open(PATH, "w", encoding="utf-8").write(s)
    print("替换 %d 处，共 %d 条词条" % (n, len(G)))

    left = set()
    for m in re.finditer(r'\b(?:link|action|toggle|choice|number|slider|info|label)\s*\(\s*"([^"]*[A-Za-z][^"]*)"', s):
        left.add(m.group(1))
    if left:
        print("\n仍是英文的显示标签 %d 条:" % len(left))
        for x in sorted(left):
            print("   ", x)
    else:
        print("\n所有显示标签均已中文")


if __name__ == "__main__":
    main()
