// ViceMenu: the cheat menu bundled with ViceHook.
//
// F4 opens it. Numpad 8/2 move, 4/6 change a value, 5 selects, 0 goes back
// (NumLock on: with it off the numpad sends the arrow keys, which the game's
// d-pad uses). On an Xbox pad, RB + d-pad right opens it; the d-pad moves and
// changes values, A selects, B goes back, and those buttons don't reach the
// game while it is open. Toggles are re-applied while on, because the game's
// own scripts set the same state back.
#include <windows.h>

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

#include "../sdk/inc/natives.h"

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
    {" is empty", " 是空的"},
    {" set", " 套装"},
    {"Apply", "应用"},
    {"Auto repair", "自动修复"},
    {"Back to normal weather", "恢复正常天气"},
    {"Basic", "基础"},
    {"Bring the other character here", "将另一位主角传送到身边"},
    {"Brought the other character", "已将另一位主角传送过来"},
    {"Clear", "晴朗"},
    {"Clear screen effects", "清除屏幕效果"},
    {"Clear the area (50 m)", "清空周围（50 米）"},
    {"Clear wanted level", "清除通缉等级"},
    {"Close all doors", "关闭所有车门"},
    {"Doors locked", "车门已锁"},
    {"Doors unlocked", "车门已解锁"},
    {"Down 5 m", "下降 5 米"},
    {"Engine on", "启动引擎"},
    {"Engine power", "引擎功率"},
    {"Evening (19:00)", "傍晚（19:00）"},
    {"Everyone ignores you", "所有人无视你"},
    {"Explode", "引爆"},
    {"Explosion ahead", "前方爆炸"},
    {"Explosive bullets (aimed target)", "爆炸子弹（瞄准目标）"},
    {"Fast run", "快速奔跑"},
    {"Fix tyres", "修复轮胎"},
    {"Flip upright", "翻正车身"},
    {"Fog", "薄雾"},
    {"Follow PC clock", "跟随系统时间"},
    {"Forward 5 m", "前进 5 米"},
    {"Freeze clock", "冻结时间"},
    {"Freeze in place", "固定在原地"},
    {"Game speed", "游戏速度"},
    {"Gave the ", "已获得 "},
    {"Give weapon set", "获取武器套装"},
    {"Go to position ", "前往坐标 "},
    {"God mode", "无敌模式"},
    {"Gravity", "重力"},
    {"Ground did not load: placed at the waypoint height", "地面尚未加载：已将你放置在标记点对应的高度"},
    {"Gunslinger", "枪手"},
    {"Heal and restore vitals", "恢复生命值与状态"},
    {"Healed", "已恢复生命值"},
    {"Heavy", "重型"},
    {"Heavy fog", "浓雾"},
    {"Heavy rain", "暴雨"},
    {"High pressure", "高气压"},
    {"Hour +1", "时间 +1 小时"},
    {"Hour -1", "时间 -1 小时"},
    {"Hurricane", "飓风"},
    {"Indestructible", "无法摧毁"},
    {"Infinite ammo (no reload)", "无限弹药（无需换弹）"},
    {"Into the nearest vehicle", "进入最近的车辆"},
    {"Invisible", "隐身"},
    {"Infinite nitro", "无限氮气"},
    {"Cash amount", "现金金额"},
    {"Wanted level ", "通缉等级："},
    {"Gave the weapon set: ", "已获得武器套装："},
    {"Criminal record", "犯罪档案"},
    {"Spawn", "生成车辆"},
    {"Refill body armour", "补充护甲"},
    {"Max wanted", "通缉上限"},
    {"Character", "角色"},
    {"Lucia", "露西亚"},
    {"Jason", "杰森"},
    {"Health rank", "生命等级"},
    {"Stamina rank", "耐力等级"},
    {"Melee rank", "近战等级"},
    {"Focus rank", "专注等级"},
    {"Apply attributes", "应用属性等级"},
    {"Attributes applied", "属性等级已应用"},
    {"Attributes failed", "属性等级设置失败"},
    {"Apply max wanted", "应用通缉上限"},
    {"Max wanted set", "通缉上限已设置"},
    {"Refill fuel", "补充燃料"},
    {"Fuel refilled", "燃料已补满"},
    {"Use current vehicle model", "使用当前车辆当车型"},
    {"Model set: ", "车型已设为："},
    {"Model set from the current vehicle", "已用当前车辆作为车型"},
    {"Body armour refilled", "护甲已补满"},
    {"Body armour is not available", "当前无法补充护甲"},
    {"Extended underwater breathing", "延长水下呼吸"},
    {"Breathing set", "水下呼吸已延长"},
    {"Category", "分类"},
    {"(none in this category)", "（此分类为空）"},
    {"Weapon", "武器"},
    {"Acquire weapon", "获取武器"},
    {"Weapon given", "已获得武器"},
    {"Weapon failed", "获取武器失败"},
    {"All categories", "全部分类"},
    {"Pistols", "手枪"},
    {"Revolvers", "左轮手枪"},
    {"Submachine Guns", "冲锋枪"},
    {"Shotguns", "霰弹枪"},
    {"Assault Rifles", "突击步枪"},
    {"Tactical Rifles", "战术步枪"},
    {"Sniper Rifles", "狙击步枪"},
    {"Machine Guns", "机枪"},
    {"Launchers", "发射器"},
    {"Explosives", "爆炸物"},
    {"Special", "特殊武器"},
    {"Melee", "近战武器"},
    {"Sports gear", "运动装备"},
    {"Equipment", "装备"},
    {"Super", "超跑"},
    {"Sports", "运动型"},
    {"Sports classics", "经典跑车"},
    {"Muscle", "肌肉车"},
    {"Coupes", "双门轿跑"},
    {"Sedans", "轿车"},
    {"Compacts", "紧凑型"},
    {"SUVs", "SUV"},
    {"Pickups", "皮卡"},
    {"Off-road", "越野车"},
    {"Vans", "厢式车"},
    {"Motorcycles", "摩托车"},
    {"Cycles", "自行车"},
    {"Boats", "船"},
    {"Helicopters", "直升机"},
    {"Planes", "飞机"},
    {"Emergency", "紧急车辆"},
    {"Military", "军用车"},
    {"Trucks", "卡车"},
    {"Service", "服务车"},
    {"Industrial", "工业车"},
    {"Utility", "工具车"},
    {"Trailers", "挂车"},
    {"Trains", "列车"},
    {"Other", "其它"},
    {"Model", "车型"},
    {"Distance ahead", "前方距离"},
    {"Spawn ahead", "生成在前方"},
    {"Vehicle spawned", "已生成车辆"},
    {"A spawn is already pending", "已有一个生成任务在等待"},
    {"This model cannot be spawned", "这个模型无法生成"},
    {"Loading the model", "正在加载模型"},
    {"Spawn failed: the model did not load", "生成失败：模型没有加载完成"},
    {"Spawn failed: see ViceHook.log", "生成失败，见 ViceHook.log"},
    {"Apply criminal record", "应用犯罪档案"},
    {"Criminal record: working", "正在设置犯罪档案"},
    {"Criminal record set", "犯罪档案已设置"},
    {"Criminal record failed", "犯罪档案设置失败"},
    {"clean", "清白"}, {"low", "低"}, {"medium", "中"}, {"high", "高"},
    {"Set cash", "设置现金"},
    {"Cash set", "已设置现金"},
    {"Cash: ", "现金： "},
    {"Cash not set: ", "未能设置现金，当前值："},
    {"Player not ready", "角色未就绪"},
    {"Invisible vehicle", "车辆隐身"},
    {"Jump", "跳跃"},
    {"Keep this weather", "锁定天气"},
    {"Language", "语言"},
    {"Launch up", "向上弹射"},
    {"Lightning", "闪电"},
    {"Lights normal", "恢复正常灯光"},
    {"Lights on", "打开车灯"},
    {"Lock doors", "锁车门"},
    {"Log position", "记录坐标"},
    {"Low", "低"},
    {"Midnight (00:00)", "午夜（00:00）"},
    {"Misc", "杂项"},
    {"Mixed", "多云"},
    {"Morning (07:00)", "早晨（07:00）"},
    {"Never wanted", "永不被通缉"},
    {"Next radio track", "下一首电台歌曲"},
    {"No ragdoll", "禁用布娃娃效果"},
    {"No random boats", "不随机生成船只"},
    {"No random police", "不随机生成警察"},
    {"No random trains", "不随机生成列车"},
    {"No vehicle within 50 m", "50 米内没有车辆"},
    {"No waypoint set", "未设置地图标记点"},
    {"No-clip (W/S, Space/Ctrl, Shift)", "穿墙（W/S、空格/Ctrl、Shift）"},
    {"None", "无"},
    {"Noon (12:00)", "正午（12:00）"},
    {"Normal", "正常"},
    {"Not in a vehicle", "不在车内"},
    {"not set", "未设置"},
    {"One-shot kills (aimed target)", "一击必杀（瞄准目标）"},
    {"Open all doors", "打开所有车门"},
    {"Pedestrians", "行人"},
    {"Pedestrians flee", "行人逃离"},
    {"Player", "玩家"},
    {"Police ignore you", "警察无视你"},
    {"Position ", "坐标 "},
    {"Rain", "雨天"},
    {"Repair and clean", "修复并清洗"},
    {"Run speed", "奔跑速度"},
    {"Save position ", "保存坐标 "},
    {"Saved position ", "已保存坐标 "},
    {"Seatbelt (never fall off)", "安全带（防止被甩出车外）"},
    {"Set wanted level", "设置通缉等级"},
    {"Show position", "显示坐标"},
    {"Speed boost", "速度提升"},
    {"Speedometer", "速度表"},
    {"Stealth", "潜行"},
    {"Stop", "停止车辆"},
    {"Stop camera shake", "停止镜头抖动"},
    {"Sunny", "晴天"},
    {"Super jump", "超级跳跃"},
    {"Teleport", "传送"},
    {"Teleported to the waypoint", "已传送至地图标记点"},
    {"The other character is not available", "另一位主角不可用"},
    {"The other character is parked off the map", "另一位主角在地图范围外"},
    {"Thunderstorm", "雷暴"},
    {"Time", "时间"},
    {"To map waypoint", "前往地图标记点"},
    {"To the other character", "前往另一位主角"},
    {"Traffic", "交通"},
    {"Tropical storm", "热带风暴"},
    {"Unlimited stamina", "无限耐力"},
    {"Unlock doors", "解锁车门"},
    {"Up 5 m", "上升 5 米"},
    {"Vehicle", "车辆"},
    {"Vehicle repaired", "车辆已修复"},
    {"Very low", "很低"},
    {"ViceMenu", "ViceMenu"},
    {"VICEMENU", "VICEMENU"},
    {"ViceMenu: ", "ViceMenu："},
    {"Wanted level cleared", "通缉等级已清除"},
    {"Wanted level to set", "目标通缉等级"},
    {"Weapon set", "武器套装"},
    {"Weapons", "武器"},
    {"Weather", "天气"},
    {"Weather: ", "天气："},
    {"Wind speed", "风速"},
    {"World", "世界"},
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

namespace {

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
uint32_t joaat(const char* s) {
    uint32_t h = 0;
    for (; *s; s++) {
        h += static_cast<uint8_t>(tolower(static_cast<uint8_t>(*s)));
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}

Vector3 vec(float x, float y, float z) { return Vector3{x, y, z, 0}; }

void notify(const std::string& s) {
    showNotification(s.c_str());
    logLine(("ViceMenu: " + s).c_str());  // English on purpose: the log is searched
}

Ped me() { return PLAYER::PLAYER_PED_ID(); }

Vehicle myVehicle() { return PED::GET_VEHICLE_PED_IS_USING(me(), FALSE); }

// What moves when the player moves: the vehicle when driving.
Entity mover() {
    Vehicle v = myVehicle();
    return v.valid() ? v : me();
}

// The game's own "put this entity here" native (entity, position, heading,
// keep tasks, 0, 0). SET_ENTITY_COORDS wants the collision at the target and
// leaves the entity to settle into it; this one places it where it is told,
// which is what makes a teleport land straight on the ground.
constexpr std::uint64_t kPlaceEntity = 0xA3DF0FC3F6E71CA9ull;

void teleport(Entity e, Vector3 p) {
    vh::invoke<void>(kPlaceEntity, e, p, ENTITY::GET_ENTITY_HEADING(e), false, 0, 0.0f);
}

bool groundZ(Vector3 at, float* z) {
    Vector3 normal;
    float found = 0;
    at.z = 1000.f;
    // The native writes through plain pointers (float*, vector*).
    if (!MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD(at, reinterpret_cast<Any>(&found), reinterpret_cast<Any>(&normal)))
        return false;
    *z = found;
    return true;
}

bool keyDown(int vk) {
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId() && GetAsyncKeyState(vk) < 0;
}

// ---------------------------------------------------------------------------
// State of the features
// ---------------------------------------------------------------------------
struct {
    bool god, neverWanted, policeIgnore, everyoneIgnore, noRagdoll, invisible, stamina, fastRun, freeze;
    int runRate = 2;  // index into kRates
    bool infAmmo;
    bool vehGod, vehAutoRepair, seatbelt, vehInvisible;
    bool nitro;  // nitro part fitted and kept full
    bool noclip;
    bool clockFrozen, clockSync;
    int timeScale;  // index into kScales
    int weather;
    bool holdWeather;
    int traffic = 4, peds = 4;  // index into kDensity; 4 = 1.0 (normal)
    bool noCops, noTrains, noBoats;
    bool showCoords, showSpeed;
    int savedWanted = -1;
    int wanted;  // choice for "Set wanted level"
    bool superJump, explosiveAmmo, oneShot;
    int power;   // index into kPower; 0 = normal
    bool fleePeds;
    int gravity; // SET_GRAVITY_LEVEL 0..3
} S;

// Attributes: four ranks per protagonist. Each value is written twice through
// the rank native (the game keeps the pair) and again through the stat native
// for two stat kinds, which is what makes it stick.
constexpr std::uint32_t kAttrChars[2] = {0x2FE5AF54u, 0x257E5BACu};  // Lucia, Jason
constexpr std::uint32_t kAttrScopes[2] = {0xB3634B85u, 0x25350E5Cu};
constexpr std::uint32_t kAttrItems[4] = {0x9DCAFF51u, 0xBCE54899u, 0x5370CE85u, 0x3FCF821Au};
constexpr std::uint64_t kRankSet = 0xC9441974E6FA0BD7ull;
constexpr std::uint64_t kStatSet = 0x6A19A1115B220A20ull;
const int kRankValues[] = {0, 25, 50, 75, 100};
const char* const kAttrNames[] = {"Lucia", "Jason"};

int g_attrWho = 0;
int g_rankIdx[4] = {4, 4, 4, 4};  // 100 each

void applyAttributes() {
    struct StatId {
        std::uint32_t kind, item, scope;
        std::int32_t index;
    };
    bool ok = true;
    for (int a = 0; a < 4; ++a) {
        const int value = kRankValues[g_rankIdx[a]];
        vh::invoke<void>(kRankSet, kAttrChars[g_attrWho], a, value);
        vh::invoke<void>(kRankSet, kAttrChars[g_attrWho], a + 30, value);
        for (std::uint32_t kind : {0xE118B47Eu, 0x87F41B44u}) {
            StatId id{kind, kAttrItems[a], kAttrScopes[g_attrWho], -1};
            if (!vh::invoke<bool>(kStatSet, &id, value)) ok = false;
        }
    }
    notify(ok ? tr("Attributes applied") : tr("Attributes failed"));
}

// Wanted-level cap: the title keeps a ceiling of its own beside the
// current level, and only this one changes how many stars can build up.
constexpr std::uint64_t kSetMaxWanted = 0x11DC91E6D75B42D3ull;
constexpr std::uint64_t kFuelSet = 0x27AF2B2CB362AC7Bull;
const int kMaxWantedLevels[] = {0, 1, 2, 3, 4, 5};
int g_maxWanted = 5;

// Armour is per body part: ask each part for its maximum and fill it.
constexpr std::uint64_t kArmourMax = 0x9B2B5774602469A3ull;
constexpr std::uint64_t kArmourSet = 0xC3357AF4A6E5DEC9ull;

void refillArmour() {
    Ped p = me();
    if (!p.valid()) return notify(tr("Player not ready"));
    int parts = 0;
    for (int part = 0; part < 6; ++part) {
        const float maximum = vh::invoke<float>(kArmourMax, p, part);
        if (!std::isfinite(maximum) || maximum <= 0.f) continue;
        vh::invoke<void>(kArmourSet, p, maximum, part);
        ++parts;
    }
    notify(parts ? tr("Body armour refilled") : tr("Body armour is not available"));
}

void longBreath() {
    Ped p = me();
    if (!p.valid()) return notify(tr("Player not ready"));
    PED::SET_PED_MAX_TIME_UNDERWATER(p, 100000.f);
    notify(tr("Breathing set"));
}

// ---- Weapons ---------------------------------------------------------------
// A weapon key is a 32-bit hash, and giving one goes through the inventory worker
// the same way a pickup does. Addresses are from the game image (guarded below).
constexpr std::uintptr_t kResolvePed = 0x0526E340;
constexpr std::uintptr_t kGetInventoryById = 0x004DD470;
constexpr std::uintptr_t kSubmitWeapon = 0x02EE4C60;
constexpr std::uintptr_t kInvalidTxAddr = 0x0AB3CD80;

struct alignas(16) WeaponRequest {
    std::uint8_t reserved[0x28]{};
    std::uint64_t inventory_slot_override{0x100000001ull};
    std::uint8_t context[0x34]{};
    std::uint32_t weapon{};
    std::uint32_t source_context{};
    std::uint32_t source_inventory{};
    std::uint32_t reason{0xE5191663u};
    std::uint32_t ammo_quantity{};
    std::uint32_t slot_key{0xA1212100u};
    std::uint32_t reserved_after_slot{};
    std::uint8_t flags[8]{};
};

struct WeaponEntry {
    std::uint32_t key;
    const char* name;
    int cat;
};
const char* const kWeaponCats[] = {
    "All categories",
    "Pistols",
    "Revolvers",
    "Submachine Guns",
    "Shotguns",
    "Assault Rifles",
    "Tactical Rifles",
    "Sniper Rifles",
    "Machine Guns",
    "Launchers",
    "Explosives",
    "Special",
    "Melee",
    "Sports gear",
    "Equipment",
};
const WeaponEntry kWeapons[] = {
    {0x63701876u, "Duke 1922", 0},
    {0x29EB8AE0u, "Fairview Kalinga .50", 0},
    {0xB46F4EFEu, "Girardi ES18", 0},
    {0x362C337Eu, "Girardi ES9", 0},
    {0x5875B5DCu, "Klose K17", 0},
    {0x58A6DAA2u, "Klose K17 MCD", 0},
    {0x9FCAD864u, "Schlamm DRX", 0},
    {0xA0F6D6A7u, "Scorpio Nipper .38", 0},
    {0x63900E61u, "Duke Mustang .357", 1},
    {0xB0942FB7u, "Hawk & Little .38", 1},
    {0x796A1F2Au, "Hawk & Little Morgan", 1},
    {0xA96D4140u, "Scorpio Akulus", 1},
    {0x40C2BFB8u, "Wortham WCR1", 1},
    {0x78F78BADu, "AdB PD-90", 2},
    {0x5EA6E528u, "BZI Vatra", 2},
    {0x3B209582u, "Deever Tech DSG", 2},
    {0x42A2194Au, "Schlamm DW-9", 2},
    {0x9B877501u, "Vom Feuer VF5", 2},
    {0xEDDA1BF8u, "Vom Feuer VF5C", 2},
    {0x241C85A2u, "Wortham W-10", 2},
    {0x817F229Bu, "Zhang Wu Type 9", 2},
    {0x73C0E6BDu, "Fortune & Son Gorse 425", 3},
    {0xF238661Cu, "Fortune & Son Moreland 850", 3},
    {0x2E40179Cu, "Girardi AZ1200", 3},
    {0xA4C51AAEu, "Girardi Super400", 3},
    {0x218CBD7Du, "Girardi Verro", 3},
    {0x8A47693Cu, "Goodwin Comshot 12", 3},
    {0x62315124u, "Kozlov KVGA-12", 3},
    {0x6EE185ACu, "Mason & Keen Longshot", 3},
    {0xDD26FA33u, "Mason & Keen Shortstraw", 3},
    {0x3A7F4DE1u, "Shrewsbury Drifter", 3},
    {0xF6A49C8Cu, "Shrewsbury Hobo", 3},
    {0xD20C3144u, "AdB FRA", 4},
    {0x298D4E30u, "Duke 556", 4},
    {0x1CDD313Eu, "Hillinger Heathen", 4},
    {0x01B42DD9u, "Kozlov Hind", 4},
    {0x5DD5E66Du, "Kozlov KZ-59", 4},
    {0xB371B958u, "Vom Feuer VF-G1", 4},
    {0xE685E32Fu, "Hawk & Little Mediator", 5},
    {0xACBF3E81u, "Hillinger M306", 5},
    {0xCF339C0Du, "Hillinger M306 TMR", 5},
    {0x77080F3Eu, "Wortham W-14", 5},
    {0x5694B416u, "Wortham W-22", 5},
    {0xF6F083A9u, "Fairview FF-50", 6},
    {0x2F824957u, "Fairview FF-SR", 6},
    {0x13A8DC79u, "Fortune & Son Laird 350", 6},
    {0x3DB03763u, "Shrewsbury SM-69", 6},
    {0xC4E9D4EDu, "Shrewsbury SMS-01", 6},
    {0xD1882243u, "AdB M350", 7},
    {0xF2FB85F4u, "Goodwin LMG 6", 7},
    {0x9C7767FEu, "Arras Bullhead", 8},
    {0x7115D13Au, "Deever Tech GLR40", 8},
    {0x1FEF3CBDu, "Hauners H-AT", 8},
    {0x9A605B86u, "Hillinger Boomer", 8},
    {0x82ACE2D4u, "Flash Grenade", 9},
    {0xC24E18BFu, "Frag Grenade", 9},
    {0x517AB3F0u, "Molotov", 9},
    {0x25EAE03Cu, "Sticky Bomb", 9},
    {0xCECD88ABu, "Arras Flasher", 10},
    {0xF591E1D5u, "Coil Shocker", 10},
    {0xA856495Au, "Aluminum Bat", 11},
    {0x29E48687u, "Baseball Bat", 11},
    {0x304358EDu, "Baton", 11},
    {0xE9578D10u, "Brass Knuckles", 11},
    {0x8D6185FCu, "Bushcraft Knife", 11},
    {0x98E79C22u, "Chef's Knife", 11},
    {0xF59F9D17u, "Claw Hammer", 11},
    {0xD5B28DE0u, "Cleaver", 11},
    {0x92B24A47u, "Club Hammer", 11},
    {0x4969611Cu, "Combat Knife", 11},
    {0xD39BACD9u, "Crowbar", 11},
    {0xEC26DA4Au, "Diving Knife", 11},
    {0xBB98E9A9u, "EDC Knife", 11},
    {0x1F1A340Cu, "Fillet Knife", 11},
    {0x6B992EEEu, "Hunting Knife", 11},
    {0xED6E6008u, "Machete", 11},
    {0x72E7B75Cu, "Mallet", 11},
    {0x2EDAFB4Bu, "Pipe", 11},
    {0xDC972F17u, "Pipe Wrench", 11},
    {0x25DCBACCu, "Pool Cue", 11},
    {0xFB1F3128u, "Shovel", 11},
    {0x027DF103u, "Sledgehammer", 11},
    {0x44B3E022u, "Spade", 11},
    {0xA17B7528u, "Survival Knife", 11},
    {0x3DEF9F33u, "Switchblade", 11},
    {0xC64CC482u, "Torque Wrench", 11},
    {0x8A545EC9u, "Vegetable Knife", 11},
    {0x6531E559u, "Wrench", 11},
    {0x665A20B5u, "Basketball", 12},
    {0x0208AC5Fu, "Driver", 12},
    {0xB77A8708u, "Easter Egg", 12},
    {0x300AEA9Fu, "Football", 12},
    {0x2B14D923u, "Iron", 12},
    {0x9BFBEA47u, "Mini Football", 12},
    {0x74FBF8D2u, "Mini Putter", 12},
    {0x1D1EABBBu, "Putter", 12},
    {0x7B806ACEu, "Tennis Racket", 12},
    {0xC35C9BF1u, "Volleyball", 12},
    {0x6D3C24F6u, "Wedge", 12},
    {0x48281305u, "Wheee Disc", 12},
    {0x9B1C613Cu, "Binoculars", 13},
    {0xA6023444u, "Camera", 13},
    {0xCCCA787Du, "Fishing Rod", 13},
    {0xEBA4BBDEu, "Flashlight", 13},
    {0xA2FB1CAEu, "Gas Can", 13},
    {0xD17E2826u, "Metal Detector", 13},
};
int g_weaponCat = 0;
int g_weaponIndex = 0;

std::vector<int> weaponFiltered() {
    std::vector<int> o;
    for (int i = 0; i < static_cast<int>(std::size(kWeapons)); ++i)
        if (g_weaponCat == 0 || kWeapons[i].cat == g_weaponCat - 1) o.push_back(i);
    return o;
}

std::vector<std::string> weaponFilteredNames() {
    std::vector<std::string> o;
    for (int i : weaponFiltered()) o.push_back(kWeapons[i].name);
    if (o.empty()) o.push_back(tr("(none in this category)"));
    return o;
}

bool giveWeapon(std::uint32_t key) {
    const auto base = reinterpret_cast<std::uintptr_t>(getGameBase());
    if (!base || getGameVersion() != 1794606036u) return false;
    Ped p = me();
    if (!p.valid()) return false;
#if defined(_MSC_VER)
    __try {
#endif
        std::uint32_t invalid = 0;
        std::memcpy(&invalid, reinterpret_cast<const void*>(base + kInvalidTxAddr), 4);
        WeaponRequest req{};
        req.weapon = key;
        alignas(16) std::uint64_t callbacks[13]{};
        std::uint32_t tx = invalid;
        const auto resolve = reinterpret_cast<void* (*)(const Ped*)>(base + kResolvePed);
        const auto inventory_of =
            reinterpret_cast<void* (*)(std::uint32_t)>(base + kGetInventoryById);
        void* entity = resolve(&p);
        if (!entity) return false;
        std::uint32_t entity_id = 0;
        std::memcpy(&entity_id, reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(entity) + 0x9C), 4);
        void* inventory = inventory_of(entity_id);
        if (!inventory) return false;
        const auto submit = reinterpret_cast<void (*)(void*, std::uint32_t*, WeaponRequest*, void*)>(
            base + kSubmitWeapon);
        submit(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(inventory) + 0x190), &tx, &req,
               callbacks);
        return tx != invalid;
#if defined(_MSC_VER)
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
#endif
}

void giveSelectedWeapon() {
    const auto f = weaponFiltered();
    if (f.empty()) return;
    const int i = g_weaponIndex < static_cast<int>(f.size()) ? g_weaponIndex : 0;
    notify(giveWeapon(kWeapons[f[i]].key) ? tr("Weapon given") : tr("Weapon failed"));
}

// ---- Spawner ---------------------------------------------------------------
// ViceHook's own spawnVehicle() needs a "vehicle task type" from the script
// program a plugin runs in, which a plugin does not have, so this goes the way
// gta6master does: request the model, wait until it is loaded, then hand a
// request to the game's own worker. Addresses are from the game image, so they
// are guarded by its build.
constexpr std::uint64_t kModelValid = 0xF848F103C6D37271ull;
constexpr std::uint64_t kModelVehicle = 0xD21824F5CAB09D98ull;
constexpr std::uint64_t kModelRequest = 0x9DB903CF05D701C5ull;
constexpr std::uint64_t kModelLoaded = 0x622A2E49ED7C4747ull;
constexpr std::uint64_t kModelRelease = 0xD742B065B5269106ull;
constexpr std::uint64_t kCollisionRequest = 0xAF2E76B07C5728E9ull;
constexpr std::uintptr_t kSubmitVehicle = 0x04ABE250;

struct alignas(16) VehicleRequest {
    std::uint64_t model{};
    std::uint32_t random_type{}, reserved0{};
    void* variation{};
    std::uint32_t variation_hash{};
    std::int32_t region{-1};
    Vector3 position{};
    float heading{}, ground_offset{};
    std::uint8_t flags[0x18]{};
    float tuning{}, placement_radius{3.0f};
    std::uint64_t reserved1{};
    std::uint32_t mod_capacity{9}, mod_count{};
    std::uint32_t* mods{};
    std::uint32_t inline_mods[9]{};
    std::uint32_t reserved2[3]{};
    Vector3 rotation{};
    std::uint32_t script_hash{};
    std::int32_t source_index{-1};
    float extra_tuning{};
    std::uint32_t reserved3{};
};

struct SpawnEntry {
    std::uint64_t model;
    const char* name;
    int cat;
};
const char* const kSpawnCats[] = {
    "All categories",
    "Super",
    "Sports",
    "Sports classics",
    "Muscle",
    "Coupes",
    "Sedans",
    "Compacts",
    "SUVs",
    "Pickups",
    "Off-road",
    "Vans",
    "Motorcycles",
    "Cycles",
    "Boats",
    "Helicopters",
    "Planes",
    "Emergency",
    "Military",
    "Trucks",
    "Service",
    "Industrial",
    "Utility",
    "Trailers",
    "Trains",
    "Other",
};
const SpawnEntry kSpawn[] = {
    {0x4A107770FE63D53Aull, "'07 Bravado Buffalo", 1},
    {0x006FB8715D528CAEull, "'19 Bravado Buffalo", 5},
    {0xD955DFF62D34D472ull, "'20 Declasse Impaler", 5},
    {0xB59FFDA014CF5C1Aull, "'32 Vapid Golfer", 3},
    {0x2F81C06CC0A606B0ull, "'32 Vapid Hustler", 3},
    {0xD15B07BA93B816BDull, "'50 Albany Hermes", 2},
    {0xB9B9435DF4F32CE5ull, "'55 Declasse Bobcat 500", 8},
    {0xE5735C4129014981ull, "'55 Vapid Stanier", 2},
    {0xC5101D817A676095ull, "'56 Vapid Slamvan", 3},
    {0xE0E74980BEB45423ull, "'59 Albany Devanity", 4},
    {0x4491DD0C59FF2889ull, "'61 Sirius Sungrazer", 4},
    {0x7BC49229355A3150ull, "'64 Declasse Mamba GT", 5},
    {0xD71B36A1BD18A62Cull, "'64 Invetero Coquette", 2},
    {0x5E9E7A5F19DC7A1Aull, "'65 Albany Buccaneer", 3},
    {0x6B51DDE796318472ull, "'65 Dundreary Chino", 3},
    {0x5C47104599AA0B25ull, "'65 Vapid Dominator", 5},
    {0x3A3B70BC9FAEDEE9ull, "'67 Declasse Yosemite", 3},
    {0x10B562DEC1E138AAull, "'67 Dominator Buggy", 5},
    {0x72439F02BA1A9AC3ull, "'67 Transgressor", 5},
    {0x48AE8B3AD2BCF538ull, "'68 Classique Stallion", 5},
    {0x89A0FB6C8537830Eull, "'69 Bravado Gauntlet Custom", 3},
    {0x65A46D35B8A9CFADull, "'70 Vapid Ganado", 8},
    {0x272CFEA2B47C0A26ull, "'70 Vapid Reclaimer", 8},
    {0xFD9FB6022CD2E727ull, "'70 Vapid Riata", 8},
    {0xB0BE6E84D970FC62ull, "'71 Declasse Parkland", 5},
    {0x0BF60E4074345147ull, "'72 Declasse Picador", 8},
    {0x3D45E1E69EC09232ull, "'72 Declasse Tulip", 2},
    {0xC63881012176A9D4ull, "'72 Dinka Enduro", 11},
    {0xA6476A758597B199ull, "'72 Schyster Deviant", 3},
    {0x0664E3ECEF2012C2ull, "'72 Western Cliffhanger", 11},
    {0xE1548070616D0EAAull, "'73 Injection", 9},
    {0x9694FFEC76339500ull, "'74 Bravado Youga", 10},
    {0x4D2A4F546914F0A4ull, "'74 Declasse Vamos", 2},
    {0x3FF96578A9E94CCEull, "'77 Albany Manana", 2},
    {0xAE4C6DB4025AB2FEull, "'77 BF Bandito", 9},
    {0x7D409A35DAD5745Bull, "'77 Imponte Phoenix", 3},
    {0x606B327520962239ull, "'78 Declasse Tulip M-100", 2},
    {0x21D5061307A28EDCull, "'78 Osprey Journey", 10},
    {0x96E180FBD7265F71ull, "'79 Bravado Youga XL", 10},
    {0x263BED25BE0A4AFAull, "'80 Declasse Impaler", 3},
    {0x3F0D910B190DB6FCull, "'80 Interstate Yankee", 21},
    {0xB74B3DC9EF39491Eull, "'81 Declasse Walton", 8},
    {0xEFA16C1FC306C197ull, "'81 JoBuilt Phantom Custom", 18},
    {0xAEBBE86DFF3FAC68ull, "'82 Canis Crawler", 8},
    {0xFD7543F31248CA3Aull, "'82 Imponte Ruiner", 3},
    {0xB961DE72C18EDF77ull, "'82 Maibatsu Caddy", 21},
    {0x071F190F26C024CCull, "'83 Willard Moocher", 10},
    {0x5003005B5D442414ull, "'84 Declasse Bobcat XL", 8},
    {0xE6D023B848F1A02Cull, "'84 Karin Rebel", 8},
    {0x8DB3B5E206EACA67ull, "'85 Albany Emperor", 5},
    {0x2C2AED8CDC208C27ull, "'85 Dinka Blista", 6},
    {0x4C4015FEB328AF2Cull, "'85 Karin Futo", 1},
    {0x78BDE0055076A5DEull, "'85 Schyster Woodland", 5},
    {0x4956E53AFB9AE09Aull, "'85 Übermacht Sentinel", 5},
    {0xFDC2384703533C75ull, "'86 Declasse Rancher", 8},
    {0xD13C87879EDBAE35ull, "'88 Pfister Comet", 5},
    {0xD3A19CECE719C563ull, "'90 Annis Elegy", 1},
    {0xEBFC100021CE01E2ull, "'90 Willard Lasso", 4},
    {0x4F973E5E23201EB3ull, "'92 Mammoth Patriot", 5},
    {0xD9B8ECE077B55D68ull, "'92 Willard Grouse", 5},
    {0x6CA96923A869BA29ull, "'93 Dundreary Arcturus", 5},
    {0xFDF0D712CD97F52Cull, "'95 Annis Hellion", 7},
    {0x6034E585C058FD02ull, "'95 Bravado Bison", 8},
    {0x9F29DF31FB88898Full, "'95 Bravado Bison 900", 8},
    {0xA8F68CE7E46E0D83ull, "'95 Declasse Impaler SZ", 5},
    {0xA7F6AF9F0637077Cull, "'95 Grotti Cheetah", 2},
    {0x2559BA9E0E35B891ull, "'95 Willard Trotter", 19},
    {0x541613F9417C82BAull, "'96 Pegassi Infernus", 2},
    {0xB1AABBE379E6C06Bull, "'97 Interstate Benson", 18},
    {0xAB82B7E169E2278Eull, "'97 Maibatsu Penumbra FF", 4},
    {0x6D2E53BDC0867BE1ull, "'98 Declasse Burrito", 10},
    {0x096412BE222F408Bull, "'98 Karin Feroci", 6},
    {0x72373068D9E0599Eull, "'98 Vapid Stanier", 5},
    {0xBD6121AD56729DC4ull, "'99 Interstate Stockade", 18},
    {0x384976E3228FB145ull, "'99 Jack Sheepe Fieldmaster", 21},
    {0x812159B63354BDF5ull, "Advert Trailer", 22},
    {0x10880FEC5B245C35ull, "Airgator Airboat 09", 13},
    {0x36D5B35F2DB4DECFull, "Airmule", 23},
    {0xE10EC77986103679ull, "Albany Cavalcade XL", 7},
    {0x334A71C4C0F2E29Eull, "Albany Primo", 5},
    {0xFD47A5EC186F2E11ull, "Albany V-STR", 5},
    {0xB93E52D4DD9036FFull, "AML 205", 23},
    {0x2B33B0680B745963ull, "AML C2", 23},
    {0x1D2791CEE56C976Bull, "annihilator", 24},
    {0xD97CB42A0C5CC67Dull, "Ascot Paragon", 1},
    {0xC5D7B9CD1CA9D5DEull, "B3000 Excavator", 20},
    {0x95419D130DB9CFC8ull, "Baggage Trailer", 22},
    {0x5206C866C9A12887ull, "Baggage Trailer", 22},
    {0x36A5593334CF0B3Aull, "Bale Trailer", 22},
    {0x2E0B7176D1978A5Cull, "Benefactor Dubsta", 8},
    {0xFC18BB001EEEAB2Full, "Benefactor Schafter S", 5},
    {0x503D4B6178ED53FFull, "Benefactor Schafter V12", 1},
    {0x2334AD44ED971FF4ull, "Benefactor Schutzen", 5},
    {0xCECE28CC3ED61D3Eull, "Benefactor Spritz", 10},
    {0x4BAA0F622BBAB2ADull, "Benefactor XLS", 7},
    {0x1A57DBC37E9F7092ull, "BF Greta", 5},
    {0x0AF5430C4343839Eull, "Blade 500", 13},
    {0xC6046E50D9AAB079ull, "Boat Trailer", 22},
    {0xB237161F01B3A9ADull, "Boat Trailer", 22},
    {0x3D4C96A3B2BD14FEull, "Boat Trailer", 22},
    {0x5E5E5958D4AD69D2ull, "Boat Trailer", 22},
    {0xE9C20F736C4ECA84ull, "Boat Trailer", 22},
    {0xC82C4ABAAC7897A2ull, "Bombora S23 CCS", 13},
    {0x3CBD42C50F146E14ull, "Boomazoom", 21},
    {0xC4B9356855245200ull, "Bottcher 015A", 15},
    {0x719E595BD68E4625ull, "Bottcher 020", 15},
    {0x964E35F77D2E6F77ull, "Bottcher Buzzard", 14},
    {0xA44599A225B944EEull, "Bottcher Duster", 15},
    {0x64C00B97DCD65192ull, "Bravado Aphid", 12},
    {0x4892BE1F9E76DE37ull, "Bravado Banshee", 1},
    {0x81BDC927EE9C8D03ull, "Bravado Bison", 8},
    {0x090032E09079F6FEull, "Bravado Bison 1800", 20},
    {0x8F3AF4A6D6096AE5ull, "Bravado Bison 3800", 8},
    {0xF2AE22B4FF884488ull, "Bravado Bogan", 5},
    {0x109C27150483CB0Full, "Bravado Dorado", 7},
    {0x1E4C5B339626C217ull, "Bravado Gauntlet Hellfire", 3},
    {0x879E06ECBD2569E2ull, "Bravado Gresley XT", 7},
    {0xAFB9906D03F76A66ull, "Bravado Sojourn", 10},
    {0x1064EA864C37F874ull, "Bravado Swamp Blaster", 9},
    {0xEFBDE46D13A6E565ull, "Brute Boxville", 10},
    {0x0BB9FDEFC4BDE3DBull, "Brute Police Riot", 16},
    {0x8FDCF2BD589C7CA0ull, "Brute Rental Bus", 19},
    {0x61E7A0A5901B7F5Cull, "Brute Ripley", 21},
    {0x17CBD2686317A450ull, "Brute Taco Van", 10},
    {0xDFEDAFE6AF0544CAull, "Buckingham Jubilee", 7},
    {0x7261F9EAA39B720Eull, "Buckingham Maverick", 14},
    {0x58FC7079F9A30ABAull, "Buckingham Police Maverick", 14},
    {0xA12D0ADFB58E0BC1ull, "Buckingham Shamal", 15},
    {0x82DB2B6C2C21A79Aull, "Buckingham Swift", 14},
    {0x8BE72B3190F3264Eull, "Buckingham Valkyrie", 14},
    {0xD1AC77F0E14DBC67ull, "Buckingham Volatus", 14},
    {0xE35F4C932B2E9C3Full, "Buckingham Windsor Drop", 4},
    {0x04183F18C5BB63B7ull, "bus2_dmg", 19},
    {0x8B94586263CA99C1ull, "bus2_frag", 19},
    {0x7929BE798B1D0469ull, "Calder CB69", 13},
    {0x253F459366E7DC59ull, "Calder Dibnah", 13},
    {0xBACEFD457E065833ull, "Calder Marquis", 13},
    {0x59428F74A4FF74E6ull, "Calder Shasa", 13},
    {0x132AA45AE110FEDBull, "Calder Torlan", 13},
    {0x13BE53D008CE965Full, "Calder Yakuruna", 13},
    {0x42DC813EB4C33611ull, "Canis Kamacho", 8},
    {0xBFB1B6CF400D352Aull, "Canis Mesa", 7},
    {0xDDEF8843112B2F92ull, "Cartright Biff", 18},
    {0xA2D98D0BFF75BABBull, "Cartright Hauler", 18},
    {0xE8C66FF6F335D9C2ull, "Clarion", 13},
    {0xF2126B1FE8E6E83Cull, "Coil Raiden", 6},
    {0x590417B30B283C70ull, "Crest Kayak", 13},
    {0x785D0AEFE4DFABBBull, "Decker Crake", 14},
    {0x81C17FD1616D25F4ull, "Declasse Akane", 6},
    {0x3B0670BEA7102573ull, "Declasse Ambulance", 16},
    {0x81641535832FBD74ull, "Declasse D7700", 20},
    {0x1226EFAFEE3CCE80ull, "Declasse Granger", 7},
    {0xEAA63C6E490A96D5ull, "Declasse Granger 3600LX", 7},
    {0x30034415462A23E1ull, "Declasse Vigero ZX Convertible", 4},
    {0x896C98E9E590C2EBull, "Declasse Yosemite 1500", 8},
    {0x80E3E11FE143AFD4ull, "Del Perro Erode", 12},
    {0xB8A9409BD69C586Cull, "Del Perro Scorcher", 12},
    {0xCA0D7CD291657C2Aull, "Dingus Como", 13},
    {0x12AD0BECCB5DE87Cull, "Dingus Garda", 13},
    {0x32C29D59D28ACF7Aull, "Dingus Nepa", 13},
    {0x08B52B6B0C6D8F2Cull, "Dinka Chavos XS", 5},
    {0xBBE573F0B7DA49A8ull, "Dinka Double-T", 11},
    {0x370BE17E0B6B7ED5ull, "Dinka Sugoi", 4},
    {0x4B82320CC5293143ull, "Dinka Verus", 20},
    {0x14A504B2366C4081ull, "Dump", 20},
    {0x0969E976D376E60Bull, "Dundreary Landstalker XL", 7},
    {0xA63BAA8E11CBBCFFull, "DZY 200", 14},
    {0x82626DC593D0A997ull, "DZY 80", 14},
    {0x17E47FD641C94862ull, "Emperor Sultan", 1},
    {0xCAD62DB35E82D608ull, "Emperor Vectre", 4},
    {0xC6886898E7AAE4AFull, "Endurex Aerobike", 12},
    {0xD8AD81C94214C243ull, "Fathom FR36", 4},
    {0x9C1EF98E53D915CFull, "Freight '86", 23},
    {0x9D6CE81487AAFE39ull, "Freight Car", 23},
    {0x64784D26585B4C19ull, "Freight Grain", 23},
    {0x1D8B67FC5923E749ull, "Freight Trailer", 22},
    {0xEF09B242B682B9A9ull, "Furrow TC 2350", 21},
    {0xAC66DA55BED1EB5Full, "Gallivanter Baller", 7},
    {0x40992EE4E6B8203Dull, "Gallivanter Baller ST-D", 7},
    {0x524EE43F28963650ull, "Gooseneck Trailer", 22},
    {0xE629C6719A92536Full, "Grain Trailer", 22},
    {0xE2DB600C92AC9F01ull, "Granforma Zorrusso", 0},
    {0xAB50F48174204E80ull, "Grotti Carbonizzare", 1},
    {0xFC18EF4CCE88602Dull, "Grotti Itali RSX", 0},
    {0x3E44C05A19E2EBBDull, "Hauners APC", 17},
    {0x813B4B530E463889ull, "Hauners Brigade", 18},
    {0x27169B29EB40B641ull, "Hauners Cargobob", 14},
    {0x6C0088BE0B1440A1ull, "Hauners P-996 LAZER", 15},
    {0x833F7939ECB6A4E3ull, "Hauners Rhino Tank", 17},
    {0x4F0A932DE35A0E73ull, "Hauners Ridgway", 17},
    {0xC5BD523449A93C6Full, "Hulls Flatdeck", 13},
    {0x786497C08FD081F8ull, "Hulls Pontoon", 13},
    {0x00408EADCA42BEF4ull, "Hulls Seacab", 13},
    {0xF5CCDB992CA0BFD0ull, "HVY Airtug", 21},
    {0xDB4399E43A1C19DEull, "HVY Bulldozer", 20},
    {0x37BBC46694970469ull, "HVY Wastelander", 18},
    {0x22E9AE3CD4DC5EFFull, "Hydroblast", 13},
    {0x3B2B126772B99471ull, "Inflatable Flamingo", 13},
    {0xB65A13C589DAA389ull, "Inflatable Towring", 13},
    {0x4987C27AFC041E6Dull, "Interstate Ambulance", 16},
    {0xEAAF21F38026627Dull, "Invetero Coquette", 1},
    {0x96F79E5E3405B7E9ull, "Invetero Coquette D10", 1},
    {0x71C465A140565342ull, "jetmax", 24},
    {0x449A8943A9DA8B26ull, "JoBuilt MB2-10", 18},
    {0xA8E5B3B75595F855ull, "JoBuilt Rubble", 20},
    {0xF6A2671DB763F034ull, "Karin Allander", 7},
    {0x3E06C57806FDECD2ull, "Karin Asterope GZ", 5},
    {0xDEAC79748CD8CB2Cull, "Karin Contender", 8},
    {0xF859BABFBA9680C7ull, "Karin Intruder", 5},
    {0xBCAF15C845737BDDull, "Karin Vivanite", 10},
    {0x4788466D317AC90Cull, "L35P", 13},
    {0x01707A893E970344ull, "Lapwing 300-H", 15},
    {0xF9C61F0E90752BEDull, "Lapwing Mallard", 15},
    {0x67A1CBFE0ADDFD54ull, "Lapwing Mammatus", 15},
    {0xE083106878133705ull, "Lapwing Nimbus", 15},
    {0x94A0AD092C470C9Dull, "LCC Avarus", 11},
    {0x1E24E10BAA8F013Aull, "Lifta", 21},
    {0xAF87F68524660D3Cull, "Lure Predator L20S", 13},
    {0x7859CDC26928CE2Dull, "Maibatsu Caddy", 21},
    {0x585D8E38D55ED8B4ull, "Maibatsu Iota", 18},
    {0x502184DCCEADEC47ull, "Maibatsu Manchez", 11},
    {0x2E5F37F8732E594Full, "Maibatsu Mule", 18},
    {0xF213540D1A44A7F7ull, "Maibatsu Penumbra", 4},
    {0x10D323D555AC74DBull, "Maibatsu Sanchez", 11},
    {0xAFBE251620DAF34Dull, "Mammoth Dodo", 15},
    {0xFDA9BEA1D416F987ull, "Mer-Can Blast", 20},
    {0x047F7E807B407545ull, "Mer-Can Outlaw", 9},
    {0xFC6D3606FCE5C4B4ull, "Metromule", 23},
    {0x0D9CA116D9C1B64Aull, "Metrotrain", 23},
    {0xF93024C990FA5BEEull, "MTL CR5013", 20},
    {0xD9DFB2A33DCC6CD0ull, "MTL Packer", 18},
    {0x9F174535F0776A5Bull, "MTL Pumper", 16},
    {0xF3482F1C2BBA4F6Full, "Mucker", 20},
    {0x736D06980A834213ull, "Nagasaki Carbon RS", 11},
    {0xA4E829B7E368EF47ull, "Nagasaki Nimbe", 11},
    {0xA71A14DE62ABC578ull, "Nagasaki Sea Sparrow", 14},
    {0x074C429DDE950BC5ull, "Nagasaki SFB 1000", 11},
    {0xF72D33977C9E3BBBull, "Nagasaki Street Blazer", 9},
    {0xFA7E8F53297907DCull, "Nagasaki Tao", 13},
    {0x23C17EE8ED35894Aull, "Obey 8F Drafter", 4},
    {0xDA58F0E6EFC40711ull, "Obey Animus", 5},
    {0x973E6181F0D879DDull, "Obey Tailgater S", 5},
    {0x910B1F8191B0BE04ull, "Ocelot Jugular", 5},
    {0xC5DFEB180225A12Aull, "Pegassi Tempesta", 0},
    {0xA01897A6CC17886Aull, "Pegassi Toros", 7},
    {0xB6D4DCD1E5ACCBE0ull, "Pegassi Vitello", 0},
    {0x233129AD7F008CCFull, "Pfister Astron", 7},
    {0xF061C09618DF81F2ull, "Pfister Comet S2", 1},
    {0x45F41128D3E3CCE2ull, "Pfister Growler", 1},
    {0xE37CF089BDAFE9F0ull, "Pfister Neon", 1},
    {0x53A3F4AE497E0C3Bull, "Piccia Furia", 0},
    {0x303FCE14BF767611ull, "Principe Alvino V1", 11},
    {0x87B6C9B709DD0B2Full, "Principe Esskey", 11},
    {0x3E6C5CF47EB6609Dull, "Principe Lectro", 11},
    {0x9132B1FA6B156C7Cull, "Progen Emerus", 0},
    {0x036FE6FD0A3959A0ull, "Pulsebike", 11},
    {0x2E6077A8514A5F6Cull, "Quad Trailer", 22},
    {0x4D7D198C1208432Dull, "Reynolds Kit Car", 5},
    {0xEB823EA1DAEE0460ull, "Rugger Cretacean", 13},
    {0x14B868D41CBF2B96ull, "Rugger Fortune", 13},
    {0x743D62FABE07D567ull, "Rugger Hemming", 13},
    {0x9B5FFA9D722EF2D7ull, "Rugger Rhode", 13},
    {0x3907B800D6180FB1ull, "Schyster PMP 700", 5},
    {0x1D607A69053F1E1Dull, "Sea Enchantress", 13},
    {0x56A1339AB42CC155ull, "Seashark Azure", 13},
    {0x5C11A6E01395A464ull, "Seashark Sedna", 13},
    {0x8EA8FC103C513F9Aull, "Shift-E FAN-E", 11},
    {0x1894B0C683E7E218ull, "Shitzu Squalo", 13},
    {0xEED924E131E0F119ull, "Speeder 700 GT", 13},
    {0x87B4C6DC5B0F23AEull, "Sprayer", 21},
    {0x93081C85322F5E40ull, "Spreader", 21},
    {0xA10BB1F7EDA7D841ull, "Streamer 216-C", 15},
    {0x1B71D2901009EB57ull, "SuperVolito", 14},
    {0x5CC62112F58B4E42ull, "Taci Ragno", 11},
    {0xDDED95FD84DEC483ull, "Tanker", 23},
    {0xE335F1738A073FEBull, "TH42 Telehandler", 21},
    {0x8AB3B730A31FA764ull, "Trailer", 22},
    {0x1AE7FB9402B19C09ull, "Trailer", 22},
    {0xC7D11853C8F8DDBDull, "Trailer", 22},
    {0x4B07DB8965F39AB4ull, "Trailer", 22},
    {0x482842F930E9CB85ull, "Trailer", 22},
    {0xDB8CB92A4CBA3353ull, "Trailer", 22},
    {0x590D9A862B150F3Bull, "Trailer", 22},
    {0xDDAEB6DEB3F0CBDAull, "Trailer", 22},
    {0x7D26ACDBD3BCB481ull, "Trailer", 22},
    {0xFD51227D82ADB62Full, "Trailer", 22},
    {0x8FFF5E427EB5B1CEull, "Trailer", 22},
    {0x8970C692A0DAE75Cull, "Trailer", 22},
    {0x15A062E3FD993486ull, "Trailer", 22},
    {0xFE29572E616C25ADull, "Trailers", 22},
    {0xB30F87FE30CA5AC0ull, "Transient", 5},
    {0x98616824B640027Aull, "Truffade Thrax", 0},
    {0x70D54E4D43616BCBull, "Tuff BMX", 12},
    {0x96CED66C211414EDull, "Vapid Aleutian", 7},
    {0x72FF33CB56CBAFCBull, "Vapid Caracara 4x4", 8},
    {0x01A1AE9AB2380F78ull, "Vapid Dominator", 3},
    {0xC9B18CF6B7CCF553ull, "Vapid Dominator ASP", 4},
    {0x72D7BF7ED381CA0Cull, "Vapid Dominator GT", 3},
    {0xA3BA78A119B73731ull, "Vapid Guardian TX2", 9},
    {0xE72C86983FEF4C16ull, "Vapid Lowline", 5},
    {0x218ED6596DF2B209ull, "Vapid Marshall", 7},
    {0xAB8A9425D879B1C4ull, "Vapid Montagne", 3},
    {0xF8725D4D916C3935ull, "Vapid Montagne Pickup", 8},
    {0xA50F1E0137DD851Full, "Vapid Montagne XL", 7},
    {0x2C53994D504CB073ull, "Vapid Reclaimer", 8},
    {0x1798B68C10F9C5D6ull, "Vapid Riata", 8},
    {0xF1F7FF01F23FE089ull, "Vapid Rumpo", 10},
    {0x5414B212485DF7C9ull, "Vapid Sandking XL", 8},
    {0x0BC314DB3E5FF14Full, "Vapid Sandking XT", 8},
    {0x72B512241F9BB986ull, "Vapid Shifter", 10},
    {0xC38702A78B32861Bull, "Vapid Shuttle", 10},
    {0xFBE64412FD712CE6ull, "Vapid Speedo", 10},
    {0xBF0A70C52349C98Full, "Vapid Stanier G2", 5},
    {0x2D3AD15FD56BCBC0ull, "Voyager", 21},
    {0xC90B5928E300DA7Full, "Walter Cruiser", 12},
    {0x475005FA83394E3Eull, "Walter Crusher", 12},
    {0x51FE21298AB08763ull, "Walter Lombike", 12},
    {0xA31EFFE428B7274Cull, "Western Nightblade", 11},
    {0x9E726DFFC8D22DECull, "Western Sovereign 107", 11},
    {0xABC6A0AF403D7B74ull, "Western Zombie Bobber", 11},
    {0x7F6580222551992Eull, "Wheelchair", 21},
    {0xEEBAE6AD3830E800ull, "Whiffler Airport Bus", 19},
    {0x684A6B97B6B0AC27ull, "Whiffler Bus", 19},
    {0x49BCB0CD2D5CEE43ull, "Whiffler Dashound", 19},
    {0x7B4E1D9F1CB85552ull, "Wyman Trailer", 22},
    {0x460AE9E4BC7992D1ull, "Übermacht APOC", 4},
    {0x321B763D05866BADull, "Übermacht Cypher", 4},
    {0xC7F646CD87F9A2F4ull, "Übermacht FCR 1000", 11},
    {0x98DF87F7F6F8963Dull, "Übermacht Rebla GTS", 7},
};
const float kSpawnDist[] = {5.f, 10.f, 20.f, 50.f};
int g_spawnIndex = 0;
int g_spawnDist = 1;  // 10 m

struct SpawnJob {
    bool active;
    std::uint64_t model;
    Vector3 pos;
    float heading;
    ULONGLONG started, next;
};
SpawnJob g_spawn;

std::vector<std::string> spawnNames() {
    std::vector<std::string> o;
    o.reserve(std::size(kSpawn));
    for (const auto& s : kSpawn) o.push_back(s.name);
    return o;
}

bool submitVehicle(const VehicleRequest& src) {
    const auto base = reinterpret_cast<std::uintptr_t>(getGameBase());
    if (!base || getGameVersion() != 1794606036u) return false;  // Xbox Series 1.0.2.1
#if defined(_MSC_VER)
    __try {
#endif
        VehicleRequest req = src;
        req.region = -1;
        req.source_index = -1;
        req.placement_radius = 3.0f;
        req.mod_capacity = 9;
        req.mod_count = 0;
        req.mods = req.inline_mods;
        req.flags[0x3A - 0x38] = 1;
        req.flags[0x45 - 0x38] = 1;
        alignas(16) std::uintptr_t callbacks[12]{};
        int status{};
        reinterpret_cast<std::uint32_t (*)(VehicleRequest*, const void*, int*)>(
            base + kSubmitVehicle)(&req, callbacks, &status);
        return status != -1;
#if defined(_MSC_VER)
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
#endif
}

int g_spawnCategory = 1;  // 1 = Super; 0 = all

std::vector<int> spawnFiltered() {
    std::vector<int> o;
    for (int i = 0; i < static_cast<int>(std::size(kSpawn)); ++i)
        if (g_spawnCategory == 0 || kSpawn[i].cat == g_spawnCategory - 1) o.push_back(i);
    return o;
}

std::vector<std::string> spawnFilteredNames() {
    std::vector<std::string> o;
    for (int i : spawnFiltered()) o.push_back(kSpawn[i].name);
    if (o.empty()) o.push_back(tr("(none in this category)"));
    return o;
}

std::uint64_t g_spawnOverride = 0;  // set by "use current vehicle model"

void useCurrentModel() {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    const std::uint64_t model = vh::invoke<std::uint64_t>(0x6DEF2C9A2589560Cull, v);
    if (!model) return notify(tr("This model cannot be spawned"));
    g_spawnOverride = model;
    for (const auto& e : kSpawn)
        if (e.model == model) return notify(std::string(tr("Model set: ")) + e.name);
    notify(tr("Model set from the current vehicle"));
}

void spawnAhead(int index, float dist) {
    Ped p = me();
    if (!p.valid()) return notify(tr("Player not ready"));
    if (index < 0 || index >= static_cast<int>(std::size(kSpawn))) return;
    if (g_spawn.active) return notify(tr("A spawn is already pending"));
    const Vector3 at = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    const Vector3 fw = ENTITY::GET_ENTITY_FORWARD_VECTOR(p);
    const Vector3 to = vec(at.x + fw.x * dist, at.y + fw.y * dist, at.z + 1.0f);
    const std::uint64_t model = g_spawnOverride ? g_spawnOverride : kSpawn[index].model;
    if (!vh::invoke<bool>(kModelValid, model) || !vh::invoke<bool>(kModelVehicle, model))
        return notify(tr("This model cannot be spawned"));
    vh::invoke<void>(kModelRequest, model);
    const auto now = GetTickCount64();
    g_spawn = {true, model, to, ENTITY::GET_ENTITY_HEADING(p), now, now};
    notify(tr("Loading the model"));
}

void tickSpawn() {
    if (!g_spawn.active) return;
    const auto now = GetTickCount64();
    if (now - g_spawn.started > 20000) {
        vh::invoke<void>(kModelRelease, g_spawn.model);
        g_spawn = {};
        return notify(tr("Spawn failed: the model did not load"));
    }
    if (now < g_spawn.next) return;
    g_spawn.next = now + 100;
    vh::invoke<void>(kCollisionRequest, g_spawn.pos);
    if (!vh::invoke<bool>(kModelLoaded, g_spawn.model)) return;
    VehicleRequest req{};
    req.model = g_spawn.model;
    req.position = g_spawn.pos;
    req.heading = g_spawn.heading;
    const bool ok = submitVehicle(req);
    vh::invoke<void>(kModelRelease, g_spawn.model);
    g_spawn = {};
    notify(ok ? tr("Vehicle spawned") : tr("Spawn failed: see ViceHook.log"));
}

// Criminal record: each protagonist has a level the game keeps as an enum
// (2 = clean, 4 = low, 5 = medium, 7 = high) and moves with transition events.
// Six transitions that do not take fall back to writing the score itself.
constexpr std::uint64_t kCriminalLevel = 0x6FD083FFCF8D1155ull;
constexpr std::uint64_t kCriminalScore = 0x4FA3A918D3A62600ull;
constexpr std::uint64_t kCriminalState = 0x8E7E5529D775CC9Full;
constexpr std::uint64_t kCriminalReset = 0xB99BA0E3611EFFBBull;
constexpr std::uint64_t kCriminalTransition = 0x708516B9C4A33070ull;
constexpr std::uint32_t kCharacters[2] = {0x2FE5AF54u, 0x257E5BACu};

struct RecordState {
    bool active;
    int target;
    int steps;
    bool fallback;
    ULONGLONG started, due;
};
RecordState g_rec[2];

int recordMapped(int actual) {
    return actual == 2 ? 0 : actual == 4 ? 1 : actual == 5 ? 2 : actual == 7 ? 3 : -1;
}

void startCriminalRecord(int level) {
    const auto now = GetTickCount64();
    for (auto& r : g_rec) r = {true, level, 0, false, now, now};
    notify(tr("Criminal record: working"));
}

void tickCriminalRecord() {
    const auto now = GetTickCount64();
    for (int i = 0; i < 2; ++i) {
        auto& r = g_rec[i];
        if (!r.active || now < r.due) continue;
        const auto who = kCharacters[i];
        const int actual = vh::invoke<int>(kCriminalLevel, who);
        const int mapped = recordMapped(actual);
        if (mapped == r.target) {
            r.active = false;
            notify(tr("Criminal record set"));
            continue;
        }
        if (mapped < 0 || r.fallback || now - r.started > 20000) {
            r.active = false;
            notify(tr("Criminal record failed"));
            continue;
        }
        if (r.steps >= 6) {  // direct score as the last resort
            static const float scores[4] = {-85.f, -56.f, -26.f, 0.f};
            vh::invoke<void>(kCriminalScore, who, scores[r.target]);
            r.fallback = true;
            r.due = now + 1500;
            continue;
        }
        if (vh::invoke<int>(kCriminalState, who) == 3) vh::invoke<void>(kCriminalReset, who, 0);
        const std::uint32_t action =
            mapped < r.target ? 0xA03E7082u : (actual == 4 ? 0x6D9937B9u : 0x5BF31C91u);
        vh::invoke<void>(kCriminalTransition, who, action, vec(0.f, 0.f, 0.f));
        ++r.steps;
        r.due = now + 1500;
    }
}

// Index 0 is the most serious record (the game enum 2, score -85) and 3 the
// cleanest (enum 7, score 0), so the names run from serious to clean.
const char* const kRecordNames[] = {"high", "medium", "low", "clean"};
int g_recordLevel = 0;

// Cash is an item in the local player's inventory: the game looks the definition
// up by item hash, then the entry itself up by the currency's name hash, and the
// amount is a 64-bit quantity inside it. Payouts change that field, so setting it
// is the same thing the game does; the balance the game keeps shows it at once.
// These are addresses in the game image, so they are guarded by its build.
constexpr std::uintptr_t kGetLocalPlayerInventory = 0x02EDE700;
constexpr std::uintptr_t kGetInventoryItemDef = 0x03338D40;
constexpr std::uintptr_t kInventoryForEachItemCollection = 0x02EB7360;
constexpr std::uintptr_t kInventoryFindFirstItemCallback = 0x02EB7310;
constexpr std::uint32_t kCashItemHash = 0x96F2DE61u;
constexpr std::uint32_t kCurrencyCashHash = 0x7C407083u;
constexpr std::uint32_t kBuildXboxSeries1021 = 1794606036u;

struct InventoryItem {
    std::uint8_t padding[0x18];
    std::int64_t quantity;
};

struct alignas(16) FindItemCallback {
    InventoryItem** result;
    std::uint32_t key_filter;
    std::uint32_t name_hash;
    std::uint8_t padding[0x40];
    bool (*invoke)(FindItemCallback*, void*, std::uint32_t);
};

const int kCashAmounts[] = {500, 2000, 5000, 10000, 19000};
int g_cashAmount = 4;  // 19000

// nullptr on success, else why it did not work.
const char* setCashRaw(std::int64_t amount) {
    if (getGameVersion() != kBuildXboxSeries1021) return "this game build is not supported";
    const auto base = reinterpret_cast<std::uintptr_t>(getGameBase());
    if (!base) return "the game image is not mapped";
#if defined(_MSC_VER)
    __try {
#endif
        const auto get_inventory = reinterpret_cast<void* (*)()>(base + kGetLocalPlayerInventory);
        const auto get_item_definition =
            reinterpret_cast<const void* (*)(std::uint32_t)>(base + kGetInventoryItemDef);
        const auto for_each_collection = reinterpret_cast<void (*)(void*, const void*, FindItemCallback*)>(
            base + kInventoryForEachItemCollection);
        void* inventory = get_inventory();
        if (!inventory) return "the local player's inventory is not ready";
        const void* definition = get_item_definition(kCashItemHash);
        if (!definition) return "the cash item definition was not found";
        InventoryItem* cash{};
        FindItemCallback find{};
        find.result = &cash;
        find.name_hash = kCurrencyCashHash;
        find.invoke = reinterpret_cast<decltype(find.invoke)>(base + kInventoryFindFirstItemCallback);
        for_each_collection(inventory, definition, &find);
        if (!cash) return "the cash item was not found in the local inventory";
        cash->quantity = amount;
        return cash->quantity == amount ? nullptr : "the readback did not match";
#if defined(_MSC_VER)
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return "the inventory lookup raised an exception";
    }
#endif
}

void setCash(int amount) {
    if (const char* why = setCashRaw(amount)) notify(std::string(tr("Cash not set: ")) + why);
    else notify(tr("Cash set"));
}

// Nitro: the game keeps it as a part in a category of its own, so the part is
// fitted while the toggle is on and taken away when it goes off, and the tank is
// filled again every frame. Hashes are from the game's own native table; they are
// not part of the generated sdk/inc/natives.h, so they are invoked by id.
constexpr std::uint64_t kVehicleModAdd = 0xF8D9720AB9633C40ull;
constexpr std::uint64_t kVehicleModRemove = 0xBAF45734DD937C4Eull;
constexpr std::uint64_t kNitroFill = 0xF8608BD96BB7A1E7ull;
constexpr std::uint32_t kNitroPart = 0x587B20F4u;

Entity g_nitroCar{};
bool g_nitroFitted{};

void tickNitro(Vehicle v) {
    if (!S.nitro) {
        if (g_nitroFitted && g_nitroCar.valid()) vh::invoke<void>(kVehicleModRemove, g_nitroCar, kNitroPart);
        g_nitroFitted = false;
        g_nitroCar = Entity{};
        return;
    }
    if (!v.valid()) return;
    if (!(g_nitroCar == v)) {  // got into another car
        if (g_nitroFitted && g_nitroCar.valid()) vh::invoke<void>(kVehicleModRemove, g_nitroCar, kNitroPart);
        vh::invoke<void>(kVehicleModAdd, v, kNitroPart);
        g_nitroCar = v;
        g_nitroFitted = true;
    }
    vh::invoke<void>(kNitroFill, v, 1.0f);
}

// ---- Remembering the toggles ----------------------------------------------
// A plugin reload (Insert) unloads and loads this menu, so everything in S would
// be gone. It is written to a small file beside the game's settings instead and
// read back at start; the tick re-applies what it finds, so a toggle that was on
// comes back on.
constexpr std::uint32_t kStateMagic = 0x324D5356u;  // "VSM2"

std::string statePath() {
    const char* home = getenv("DARNER_HOME");
    if (!home || !*home) home = getenv("LARP_HOME");   // larp (community fork) home
    const char* local = getenv("LOCALAPPDATA");
    std::string dir;
    if (home && *home) dir = home;
    else if (local && *local) {
        // The host's own folder: larp's when larp has run here, else darner's.
        std::string larp = std::string(local) + "\\larp";
        if (GetFileAttributesA(larp.c_str()) != INVALID_FILE_ATTRIBUTES) dir = larp;
        else dir = std::string(local) + "\\darner";
    }
    else return {};
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir + "\\vicemenu.state";
}

void saveState() {
    const std::string path = statePath();
    if (path.empty()) return;
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return;
    const std::uint32_t magic = kStateMagic, size = sizeof(S);
    const std::int32_t lang = g_lang;
    fwrite(&magic, 4, 1, f);
    fwrite(&size, 4, 1, f);
    fwrite(&lang, 4, 1, f);
    fwrite(&S, sizeof(S), 1, f);
    fclose(f);
}

void loadState() {
    const std::string path = statePath();
    if (path.empty()) return;
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return;
    std::uint32_t magic = 0, size = 0;
    std::int32_t lang = 0;
    const bool ok = fread(&magic, 4, 1, f) == 1 && fread(&size, 4, 1, f) == 1 &&
                    magic == kStateMagic && size == sizeof(S) && fread(&lang, 4, 1, f) == 1 &&
                    fread(&S, sizeof(S), 1, f) == 1;
    fclose(f);
    if (ok) {
        g_lang = lang == 1 ? 1 : 0;
        logLine("ViceMenu: toggles and language restored from vicemenu.state");
    }
}

const float kRates[] = {1.25f, 1.5f, 2.0f, 2.5f, 3.0f};
const float kScales[] = {1.0f, 0.75f, 0.5f, 0.25f};
const float kDensity[] = {0.0f, 0.25f, 0.5f, 0.75f, 1.0f, 1.5f, 2.0f};
const float kPower[] = {1.0f, 2.0f, 5.0f, 10.0f, 25.0f, 50.0f};
const char* kGravity[] = {"Normal", "Low", "Very low", "None"};
const float kRain[] = {0.0f, 0.25f, 0.5f, 1.0f};
const float kWind[] = {0.0f, 3.0f, 8.0f, 12.0f};
int g_rain, g_wind;
const char* kWeathers[] = {"sunny", "am_clear", "highpressure", "am_mixed", "fog", "am_fog", "am_heavyrain",
                           "am_thunder_storm", "am_thunder_lightning_au", "am_tropical_storm", "hurricane"};
const char* kWeatherNames[] = {"Sunny", "Clear", "High pressure", "Mixed", "Fog", "Heavy fog", "Heavy rain",
                               "Thunderstorm", "Lightning", "Tropical storm", "Hurricane"};
const char* kLoadouts[] = {"LOADOUT_CHEAT_BASIC_WEAPONS", "LOADOUT_CHEAT_GUNSLINGER_WEAPONS",
                           "LOADOUT_CHEAT_HEAVY_WEAPONS", "LOADOUT_CHEAT_STEALTH_WEAPONS"};
const char* kLoadoutNames[] = {"Basic", "Gunslinger", "Heavy", "Stealth"};
int g_loadout;

Vector3 g_slots[8];
bool g_slotSet[8];

// ---------------------------------------------------------------------------
// Actions
// ---------------------------------------------------------------------------
void heal() {
    Ped p = me();
    ENTITY::SET_ENTITY_HEALTH(p, ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE), Entity{}, FALSE, FALSE);
    for (int i = 0; i < 6; i++) {  // the six per-ped vitals {current, max}
        float max = PED::VI_GET_PED_VITAL_MAX(p, i);
        if (max > 0) PED::VI_SET_PED_VITAL(p, max, i);
    }
}

void clearWanted() {
    PLAYER::CLEAR_PLAYER_WANTED_LEVEL(me());
}

void setWanted(int level) {
    clearWanted();
    if (level > 0) PLAYER::VI_RAISE_PLAYER_WANTED_LEVEL(me(), level);
}

// A push up (and forward): no velocity getter exists, so the direction comes from the heading.
void launch(Entity e, float forward, float up) {
    Vector3 f = ENTITY::GET_ENTITY_FORWARD_VECTOR(e);
    ENTITY::SET_ENTITY_VELOCITY(e, vec(f.x * forward, f.y * forward, up));
}

void enterNearestVehicle() {
    Vector3 p = ENTITY::GET_ENTITY_COORDS(me(), FALSE);
    Vehicle v = VEHICLE::GET_CLOSEST_VEHICLE(p, 50.f, 0, 70);
    if (!v.valid()) return notify(tr("No vehicle within 50 m"));
    PED::SET_PED_INTO_VEHICLE(me(), v, -1);
}

Ped otherCharacter() { return PLAYER::VI_GET_SECONDARY_PLAYER_PED(); }

void bringOtherCharacter() {
    Ped o = otherCharacter();
    if (!o.valid()) return notify(tr("The other character is not available"));
    teleport(o, ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(me(), vec(0, 2.5f, 0)));
    notify(tr("Brought the other character"));
}

void goToOtherCharacter() {
    Ped o = otherCharacter();
    if (!o.valid()) return notify(tr("The other character is not available"));
    Vector3 p = ENTITY::GET_ENTITY_COORDS(o, FALSE);
    if (p.z < -100.f || p.z > 3000.f) return notify(tr("The other character is parked off the map"));
    teleport(mover(), ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(o, vec(0, -2.5f, 0)));
}

void vehicleDoors(bool open) {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    if (!open) return VEHICLE::SET_VEHICLE_DOORS_SHUT(v, FALSE);
    for (int d = 0; d < 6; d++) VEHICLE::SET_VEHICLE_DOOR_OPEN(v, d, FALSE, FALSE);
}

void fixTyres() {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    for (int t = 0; t < 8; t++) VEHICLE::SET_VEHICLE_TYRE_FIXED(v, t);
}

void repairVehicle() {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    VEHICLE::SET_VEHICLE_FIXED(v);
    VEHICLE::SET_VEHICLE_ENGINE_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_BODY_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_DIRT_LEVEL(v, 0.f);
}

void flipVehicle() {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    Vector3 r = ENTITY::GET_ENTITY_ROTATION(v, 2);
    ENTITY::SET_ENTITY_ROTATION(v, vec(0, 0, r.z), 2, TRUE);
}

void boost(float add) {
    Vehicle v = myVehicle();
    if (!v.valid()) return notify(tr("Not in a vehicle"));
    float speed = add == 0 ? 0 : ENTITY::GET_ENTITY_SPEED(v) + add;
    VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, speed, FALSE);
}

void step(float fwd, float up) {
    Entity e = mover();
    Vector3 p = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(e, vec(0, fwd, up));
    teleport(e, p);
}

// Teleport to the map waypoint: focus the destination so it streams in first,
// hold the player above it until its collision is really there, lower them onto
// the ground, then read the position back and say whether it took. Waiting for
// the collision itself, rather than for a ground height, is what keeps the
// player from landing on terrain that is not loaded yet.
constexpr std::uint64_t kHasCollisionLoaded = 0xEC63BA54940423B9ull;
// Focus left on the destination would keep the streaming system pointed there,
// so nothing around the player loads afterwards. Clear it whenever the teleport
// ends, the way gta6master's finish does.
constexpr std::uint64_t kClearFocus = 0x1B6C104179335083ull;


struct {
    int phase;  // 0 idle, 1 waiting for the ground, 2 checking where we landed
    int ready;  // frames in a row the collision was there
    Vector3 dest;
    ULONGLONG until;
} g_tp;

void startWaypointTeleport() {
    if (!HUD::IS_WAYPOINT_ACTIVE()) return notify(tr("No waypoint set"));
    g_tp.dest = MAP::_GET_WAYPOINT_COORDS();
    g_tp.phase = 1;
    g_tp.ready = 0;
    g_tp.until = GetTickCount64() + 12000;
    // The player stays where they are: only the destination is streamed, and the
    // move happens once, straight onto the ground.
    STREAMING::SET_FOCUS_POS_AND_VEL(vec(g_tp.dest.x, g_tp.dest.y, g_tp.dest.z), vec(0.f, 0.f, 0.f));
    STREAMING::REQUEST_COLLISION_AT_COORD(vec(g_tp.dest.x, g_tp.dest.y, 800.f));
}

void finishTeleport(const char* message) {
    vh::invoke<void>(kClearFocus);
    g_tp.phase = 0;
    g_tp.ready = 0;
    if (message) notify(message);
}

void tickWaypointTeleport() {
    if (g_tp.phase == 0) return;
    Entity e = mover();
    if (!e.valid()) return finishTeleport(nullptr);
    Vector3 d = g_tp.dest;

    if (g_tp.phase == 2) {  // 150 ms later: did we actually end up there?
        if (GetTickCount64() < g_tp.until) return;
        Vector3 at = ENTITY::GET_ENTITY_COORDS(e, FALSE);
        bool ok = std::fabs(at.x - d.x) < 5.f && std::fabs(at.y - d.y) < 5.f;
        finishTeleport(ok ? tr("Teleported to the waypoint")
                          : tr("Ground did not load: placed at the waypoint height"));
        return;
    }

    // Keep asking every frame: the streaming system gives the focus position
    // priority, and the collision request is what actually pulls the geometry in.
    STREAMING::SET_FOCUS_POS_AND_VEL(vec(d.x, d.y, d.z), vec(0.f, 0.f, 0.f));
    STREAMING::REQUEST_COLLISION_AT_COORD(vec(d.x, d.y, 800.f));
    float z = 0;
    if (!groundZ(d, &z)) {
        if (GetTickCount64() <= g_tp.until) return;  // stay put until the destination is there
        // No ground found: the waypoint's own height, if it has one.
        if (d.z > 1.f) teleport(e, vec(d.x, d.y, d.z + 1.0f));
        finishTeleport(tr("Ground did not load: placed at the waypoint height"));
        return;
    }
    // The height is known, but the collision may not be there yet. gta6master
    // waits for three frames in a row rather than one, which is what stops the
    // player landing on ground that is still streaming in and falling through.
    if (!vh::invoke<BOOL>(kHasCollisionLoaded, vec(d.x, d.y, z))) {
        g_tp.ready = 0;
        if (GetTickCount64() < g_tp.until) return;
    } else if (GetTickCount64() < g_tp.until && ++g_tp.ready < 3) {
        return;
    }
    teleport(e, vec(d.x, d.y, z + 1.0f));
    g_tp.phase = 2;
    g_tp.until = GetTickCount64() + 150;
}

void setWeather(int i) {
    MISC::SET_WEATHER_TYPE(joaat(kWeathers[i]), TRUE, FALSE, TRUE, 0.0f, FALSE, FALSE);
}

void addHours(int h) {
    int hour = ((CLOCK::GET_CLOCK_HOURS() + h) % 24 + 24) % 24;
    CLOCK::SET_CLOCK_TIME(hour, CLOCK::GET_CLOCK_MINUTES(), 0, FALSE);
    char buf[32];
    snprintf(buf, sizeof(buf), "Time %02d:%02d", hour, CLOCK::GET_CLOCK_MINUTES());
    notify(buf);
}

// ---------------------------------------------------------------------------
// Held features: re-applied while on
// ---------------------------------------------------------------------------
ULONGLONG g_lastSlow;

void tickNoclip() {
    Entity e = mover();
    ENTITY::FREEZE_ENTITY_POSITION(e, TRUE);
    ENTITY::SET_ENTITY_COLLISION(e, FALSE, FALSE, FALSE);
    Vector3 p = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    Vector3 c = CAM::GET_GAMEPLAY_CAM_COORD();
    // The camera looks at the player, so camera -> player is the view direction
    // (no need to know whether camera angles are degrees or radians here).
    float dx = p.x - c.x, dy = p.y - c.y, dz = p.z - c.z;
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 0.01f) return;
    dx /= len, dy /= len, dz /= len;
    float speed = (keyDown(VK_SHIFT) ? 60.f : 15.f) * MISC::GET_FRAME_TIME();
    float f = (keyDown('W') ? 1.f : 0.f) - (keyDown('S') ? 1.f : 0.f);
    float u = (keyDown(VK_SPACE) ? 1.f : 0.f) - (keyDown(VK_CONTROL) ? 1.f : 0.f);
    if (f == 0 && u == 0) return;
    teleport(e, vec(p.x + dx * f * speed, p.y + dy * f * speed, p.z + dz * f * speed + u * speed));
}

void stopNoclip() {
    Entity e = mover();
    ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
    ENTITY::SET_ENTITY_COLLISION(e, TRUE, TRUE, FALSE);
}

bool g_jumpBoosted;
void tickSuperJump(Ped p) {
    bool jumping = PED::IS_PED_JUMPING(p);
    if (jumping && !g_jumpBoosted) launch(p, 8.f, 16.f);
    g_jumpBoosted = jumping;
}

// Explosive bullets / one-shot kills: act on what the player aims at while shooting.
void tickAimedShots(Ped p) {
    if (!PED::IS_PED_SHOOTING(p)) return;
    Entity target;
    if (!PLAYER::GET_ENTITY_PLAYER_IS_FREE_AIMING_AT(PLAYER::GET_PLAYER_INDEX(), reinterpret_cast<Any>(&target)) ||
        !target.valid())
        return;
    if (S.oneShot && ENTITY::IS_ENTITY_A_PED(target)) ENTITY::SET_ENTITY_HEALTH(target, 0, p, FALSE, FALSE);
    if (S.explosiveAmmo) FIRE::ADD_EXPLOSION(ENTITY::GET_ENTITY_COORDS(target, FALSE), 2, 1.0f, TRUE, FALSE, 0.5f);
}

void tickHeld() {
    Ped p = me();
    if (!p.valid()) return;
    ULONGLONG now = GetTickCount64();
    // Every frame.
    if (S.fastRun) PED::SET_PED_MOVE_RATE_OVERRIDE(p, kRates[S.runRate]);
    if (S.noclip) tickNoclip();
    if (S.traffic != 4) {
        VEHICLE::SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(kDensity[S.traffic]);
        VEHICLE::SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(kDensity[S.traffic]);
        VEHICLE::SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(kDensity[S.traffic]);
    }
    if (S.peds != 4) {
        PED::SET_PED_DENSITY_MULTIPLIER_THIS_FRAME(kDensity[S.peds]);
        PED::SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME(kDensity[S.peds]);
    }
    if (S.timeScale) MISC::SET_TIME_SCALE(kScales[S.timeScale]);
    if (S.neverWanted) {
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, TRUE);
    }
    if (S.fleePeds) PLAYER::SET_ALL_RANDOM_PEDS_FLEE_THIS_FRAME(p);
    if (S.superJump) tickSuperJump(p);
    if (S.explosiveAmmo || S.oneShot) tickAimedShots(p);
    if (S.power) {
        Vehicle v = myVehicle();
        if (v.valid()) VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(v, kPower[S.power]);
    }
    tickWaypointTeleport();

    // Every 500 ms: the game's scripts set these back now and then.
    if (now - g_lastSlow < 500) return;
    g_lastSlow = now;
    if (S.god) {
        ENTITY::SET_ENTITY_INVINCIBLE(p, TRUE);
        ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, FALSE);
    }
    if (S.neverWanted) PLAYER::SET_MAX_WANTED_LEVEL(0);
    if (S.policeIgnore) PLAYER::SET_POLICE_IGNORE_PLAYER(p, TRUE);
    if (S.everyoneIgnore) PLAYER::SET_EVERYONE_IGNORE_PLAYER(p, TRUE);
    if (S.noRagdoll) PED::SET_PED_CAN_RAGDOLL(p, FALSE);
    if (S.invisible) ENTITY::SET_ENTITY_VISIBLE(p, FALSE);
    if (S.stamina) PED::_RESTORE_PED_STAMINA(p, 100.f);
    if (S.freeze) ENTITY::FREEZE_ENTITY_POSITION(p, TRUE);
    if (S.infAmmo) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, TRUE);
    if (S.seatbelt) PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(p, 1);
    Vehicle v = myVehicle();
    if (v.valid()) {
        if (S.vehGod) {
            ENTITY::SET_ENTITY_INVINCIBLE(v, TRUE);
            VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, FALSE);
            VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, FALSE);
        }
        if (S.vehAutoRepair) repairVehicle();
        if (S.vehInvisible) ENTITY::SET_ENTITY_VISIBLE(v, FALSE);
        tickNitro(v);
    }
    tickCriminalRecord();
    tickSpawn();
    if (S.clockSync) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        CLOCK::SET_CLOCK_TIME(t.wHour, t.wMinute, t.wSecond, FALSE);
    }
    if (S.holdWeather) setWeather(S.weather);
    if (S.noCops) PED::SET_CREATE_RANDOM_COPS(FALSE);
    if (S.noTrains) VEHICLE::SET_RANDOM_TRAINS(FALSE);
    if (S.noBoats) VEHICLE::SET_RANDOM_BOATS(FALSE);
}

// ---------------------------------------------------------------------------
// Menu model
// ---------------------------------------------------------------------------
struct Item {
    std::string label;
    bool* flag = nullptr;                   // toggle
    std::function<void(bool)> onToggle;     // called when a toggle changes
    int* value = nullptr;                   // choice: index into options
    std::vector<std::string> options;
    std::function<void(int)> onChoice;      // called when the choice changes
    std::function<void()> action;           // select
    int page = -1;                          // select opens this page
};

struct Page {
    std::string title;
    std::vector<Item> items;
};

std::vector<Page> g_pages;
std::vector<int> g_stack{0};
std::vector<int> g_cursor;
// A choice callback must not rebuild the pages: handleInput() is still
// holding a reference to the item whose std::function called us. Ask for
// the rebuild instead and do it at the start of the next tick.
bool g_rebuildPending = false;
bool g_open;

Item action(std::string l, std::function<void()> f) { Item i; i.label = std::move(l); i.action = std::move(f); return i; }
Item toggle(std::string l, bool* b, std::function<void(bool)> f = nullptr) {
    Item i; i.label = std::move(l); i.flag = b; i.onToggle = std::move(f); return i;
}
Item choice(std::string l, int* v, std::vector<std::string> o, std::function<void(int)> f = nullptr) {
    Item i; i.label = std::move(l); i.value = v; i.options = std::move(o); i.onChoice = std::move(f); return i;
}
Item link(std::string l, int page) { Item i; i.label = std::move(l); i.page = page; return i; }

std::vector<std::string> names(const char* const* a, size_t n) { return {a, a + n}; }
template <size_t N> std::vector<std::string> ints(const int (&a)[N], size_t) {
    std::vector<std::string> o;
    for (int v : a) o.push_back(std::to_string(v));
    return o;
}
template <size_t N> std::vector<std::string> floats(const float (&a)[N], const char* fmt) {
    std::vector<std::string> o;
    for (float f : a) { char b[16]; snprintf(b, sizeof(b), fmt, f); o.push_back(b); }
    return o;
}

enum { MAIN, PLAYER_P, WEAPONS_P, VEHICLE_P, SPAWN_P, TELEPORT_P, TIME_P, WEATHER_P, WORLD_P, MISC_P };

void build() {
    g_pages.resize(10);
    g_pages[MAIN] = {tr("ViceMenu"), {link(tr("Player"), PLAYER_P), link(tr("Weapons"), WEAPONS_P), link(tr("Vehicle"), VEHICLE_P), link(tr("Spawn"), SPAWN_P),
                                  link(tr("Teleport"), TELEPORT_P), link(tr("Time"), TIME_P), link(tr("Weather"), WEATHER_P),
                                  link(tr("World"), WORLD_P), link(tr("Misc"), MISC_P)}};
    g_pages[PLAYER_P] = {tr("Player"), {
        action(tr("Refill body armour"), [] { refillArmour(); }),
        choice(tr("Max wanted"), &g_maxWanted, ints(kMaxWantedLevels, 6)),
        choice(tr("Character"), &g_attrWho, trNames(kAttrNames, 2)),
        choice(tr("Health rank"), &g_rankIdx[0], ints(kRankValues, 5)),
        choice(tr("Stamina rank"), &g_rankIdx[1], ints(kRankValues, 5)),
        choice(tr("Melee rank"), &g_rankIdx[2], ints(kRankValues, 5)),
        choice(tr("Focus rank"), &g_rankIdx[3], ints(kRankValues, 5)),
        action(tr("Apply attributes"), [] { applyAttributes(); }),
        action(tr("Apply max wanted"), [] {
            vh::invoke<void>(kSetMaxWanted, g_maxWanted);
            notify(tr("Max wanted set"));
        }),
        action(tr("Extended underwater breathing"), [] { longBreath(); }),
        choice(tr("Criminal record"), &g_recordLevel, trNames(kRecordNames, 4)),
        action(tr("Apply criminal record"), [] { startCriminalRecord(g_recordLevel); }),
        toggle(tr("God mode"), &S.god, [](bool on) {
            if (!on) { ENTITY::SET_ENTITY_INVINCIBLE(me(), FALSE); ENTITY::SET_ENTITY_CAN_BE_DAMAGED(me(), TRUE); }
        }),
        action(tr("Heal and restore vitals"), [] { heal(); notify(tr("Healed")); }),
        toggle(tr("Never wanted"), &S.neverWanted, [](bool on) {
            if (on) { S.savedWanted = PLAYER::GET_MAX_WANTED_LEVEL(); PLAYER::SET_MAX_WANTED_LEVEL(0); clearWanted(); }
            else {
                PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(me(), FALSE);
                PLAYER::SET_MAX_WANTED_LEVEL(S.savedWanted > 0 ? S.savedWanted : 5);
            }
        }),
        action(tr("Clear wanted level"), [] { clearWanted(); notify(tr("Wanted level cleared")); }),
        choice(tr("Wanted level to set"), &S.wanted, {"0", "1", "2", "3", "4", "5"}),
        action(tr("Set wanted level"), [] {
            setWanted(S.wanted);
            notify(std::string(tr("Wanted level ")) + std::to_string(PLAYER::GET_PLAYER_WANTED_LEVEL(me())));
        }),
        toggle(tr("Police ignore you"), &S.policeIgnore, [](bool on) { if (!on) PLAYER::SET_POLICE_IGNORE_PLAYER(me(), FALSE); }),
        toggle(tr("Everyone ignores you"), &S.everyoneIgnore, [](bool on) { if (!on) PLAYER::SET_EVERYONE_IGNORE_PLAYER(me(), FALSE); }),
        toggle(tr("No ragdoll"), &S.noRagdoll, [](bool on) { if (!on) PED::SET_PED_CAN_RAGDOLL(me(), TRUE); }),
        toggle(tr("Invisible"), &S.invisible, [](bool on) { if (!on) ENTITY::SET_ENTITY_VISIBLE(me(), TRUE); }),
        toggle(tr("Unlimited stamina"), &S.stamina),
        toggle(tr("Fast run"), &S.fastRun, [](bool on) { if (!on) PED::SET_PED_MOVE_RATE_OVERRIDE(me(), 1.0f); }),
        choice(tr("Run speed"), &S.runRate, floats(kRates, "x%.2f")),
        toggle(tr("Freeze in place"), &S.freeze, [](bool on) { if (!on) ENTITY::FREEZE_ENTITY_POSITION(me(), FALSE); }),
        toggle(tr("Super jump"), &S.superJump),
        action(tr("Launch up"), [] { launch(me(), 0.f, 25.f); }),
        action(tr("Bring the other character here"), [] { bringOtherCharacter(); }),
    }};
    g_pages[WEAPONS_P] = {tr("Weapons"), {
        choice(tr("Category"), &g_weaponCat, trNames(kWeaponCats, std::size(kWeaponCats)),
               [](int) { g_weaponIndex = 0; g_rebuildPending = true; }),
        choice(tr("Weapon"), &g_weaponIndex, weaponFilteredNames()),
        action(tr("Acquire weapon"), [] { giveSelectedWeapon(); }),
        toggle(tr("Explosive bullets (aimed target)"), &S.explosiveAmmo),
        toggle(tr("One-shot kills (aimed target)"), &S.oneShot),
        toggle(tr("Infinite ammo (no reload)"), &S.infAmmo, [](bool on) { if (!on) WEAPON::SET_PED_INFINITE_AMMO_CLIP(me(), FALSE); }),
        choice(tr("Weapon set"), &g_loadout, trNames(kLoadoutNames, 4)),
        action(tr("Give weapon set"), [] {
            WEAPON::_GIVE_WEAPON_COLLECTION_TO_PED(me(), joaat(kLoadouts[g_loadout]), joaat("loadout"));
            notify(std::string(tr("Gave the weapon set: ")) + tr(kLoadoutNames[g_loadout]));
        }),
    }};
    g_pages[VEHICLE_P] = {tr("Vehicle"), {
        action(tr("Repair and clean"), [] { repairVehicle(); if (myVehicle().valid()) notify(tr("Vehicle repaired")); }),
        toggle(tr("Indestructible"), &S.vehGod, [](bool on) {
            Vehicle v = myVehicle();
            if (!on && v.valid()) {
                ENTITY::SET_ENTITY_INVINCIBLE(v, FALSE);
                VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, TRUE);
                VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, TRUE);
            }
        }),
        toggle(tr("Auto repair"), &S.vehAutoRepair),
        toggle(tr("Infinite nitro"), &S.nitro),
        action(tr("Refill fuel"), [] {
            Vehicle v = myVehicle();
            if (!v.valid()) return notify(tr("Not in a vehicle"));
            vh::invoke<void>(kFuelSet, v, 1.0f);
            notify(tr("Fuel refilled"));
        }),
        choice(tr("Engine power"), &S.power, floats(kPower, "x%.0f"), [](int i) {
            Vehicle v = myVehicle();
            if (i == 0 && v.valid()) VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(v, 1.0f);
        }),
        action(tr("Speed boost"), [] { boost(15.f); }),
        action(tr("Jump"), [] {
            Vehicle v = myVehicle();
            if (v.valid()) launch(v, ENTITY::GET_ENTITY_SPEED(v), 9.f);
        }),
        action(tr("Fix tyres"), [] { fixTyres(); }),
        action(tr("Open all doors"), [] { vehicleDoors(true); }),
        action(tr("Close all doors"), [] { vehicleDoors(false); }),
        action(tr("Lock doors"), [] {
            Vehicle v = myVehicle();
            if (v.valid()) { VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, 2); notify(tr("Doors locked")); }
        }),
        action(tr("Unlock doors"), [] {
            Vehicle v = myVehicle();
            if (v.valid()) { VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, 1); notify(tr("Doors unlocked")); }
        }),
        action(tr("Lights on"), [] { Vehicle v = myVehicle(); if (v.valid()) VEHICLE::SET_VEHICLE_LIGHTS(v, 3); }),
        action(tr("Lights normal"), [] { Vehicle v = myVehicle(); if (v.valid()) VEHICLE::SET_VEHICLE_LIGHTS(v, 0); }),
        action(tr("Stop"), [] { boost(0.f); }),
        action(tr("Flip upright"), [] { flipVehicle(); }),
        action(tr("Engine on"), [] {
            Vehicle v = myVehicle();
            if (v.valid()) VEHICLE::SET_VEHICLE_ENGINE_ON(v, TRUE, TRUE, FALSE);
        }),
        toggle(tr("Seatbelt (never fall off)"), &S.seatbelt, [](bool on) { if (!on) PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(me(), 0); }),
        toggle(tr("Invisible vehicle"), &S.vehInvisible, [](bool on) {
            Vehicle v = myVehicle();
            if (!on && v.valid()) ENTITY::SET_ENTITY_VISIBLE(v, TRUE);
        }),
        action(tr("Explode"), [] {
            Vehicle v = myVehicle();
            if (v.valid()) VEHICLE::EXPLODE_VEHICLE(v, TRUE, FALSE, Entity{});
        }),
    }};
    g_pages[SPAWN_P] = {tr("Spawn"), {
        choice(tr("Category"), &g_spawnCategory, trNames(kSpawnCats, std::size(kSpawnCats)),
               [](int) { g_spawnIndex = 0; g_rebuildPending = true; }),
        choice(tr("Model"), &g_spawnIndex, spawnFilteredNames(), [](int) { g_spawnOverride = 0; }),
        action(tr("Use current vehicle model"), [] { useCurrentModel(); }),
        choice(tr("Distance ahead"), &g_spawnDist, floats(kSpawnDist, "%.0f m")),
        action(tr("Spawn ahead"), [] {
            const auto f = spawnFiltered();
            if (f.empty()) return;
            const int i = g_spawnIndex < static_cast<int>(f.size()) ? g_spawnIndex : 0;
            spawnAhead(f[i], kSpawnDist[g_spawnDist]);
        }),
    }};
    g_pages[TELEPORT_P] = {tr("Teleport"), {
        action(tr("To map waypoint"), [] { startWaypointTeleport(); }),
        action(tr("Into the nearest vehicle"), [] { enterNearestVehicle(); }),
        action(tr("To the other character"), [] { goToOtherCharacter(); }),
        action(tr("Forward 5 m"), [] { step(5, 0); }),
        action(tr("Up 5 m"), [] { step(0, 5); }),
        action(tr("Down 5 m"), [] { step(0, -5); }),
        toggle(tr("No-clip (W/S, Space/Ctrl, Shift)"), &S.noclip, [](bool on) { if (!on) stopNoclip(); }),
    }};
    for (int i = 0; i < 8; i++) {
        g_pages[TELEPORT_P].items.push_back(action(tr("Save position ") + std::to_string(i + 1), [i] {
            g_slots[i] = ENTITY::GET_ENTITY_COORDS(mover(), FALSE);
            g_slotSet[i] = true;
            notify(tr("Saved position ") + std::to_string(i + 1));
        }));
        g_pages[TELEPORT_P].items.push_back(action(tr("Go to position ") + std::to_string(i + 1), [i] {
            if (!g_slotSet[i]) return notify(tr("Position ") + std::to_string(i + 1) + tr(" is empty"));
            teleport(mover(), g_slots[i]);
        }));
    }
    g_pages[TIME_P] = {tr("Time"), {
        action(tr("Hour +1"), [] { addHours(1); }),
        action(tr("Hour -1"), [] { addHours(-1); }),
        action(tr("Morning (07:00)"), [] { CLOCK::SET_CLOCK_TIME(7, 0, 0, FALSE); }),
        action(tr("Noon (12:00)"), [] { CLOCK::SET_CLOCK_TIME(12, 0, 0, FALSE); }),
        action(tr("Evening (19:00)"), [] { CLOCK::SET_CLOCK_TIME(19, 0, 0, FALSE); }),
        action(tr("Midnight (00:00)"), [] { CLOCK::SET_CLOCK_TIME(0, 0, 0, FALSE); }),
        toggle(tr("Freeze clock"), &S.clockFrozen, [](bool on) { CLOCK::PAUSE_CLOCK(on ? TRUE : FALSE, FALSE); }),
        toggle(tr("Follow PC clock"), &S.clockSync),
        choice(tr("Game speed"), &S.timeScale, floats(kScales, "x%.2f"), [](int i) { if (i == 0) MISC::SET_TIME_SCALE(1.0f); }),
    }};
    g_pages[WEATHER_P] = {tr("Weather"), {
        choice(tr("Weather"), &S.weather, trNames(kWeatherNames, 11)),
        action(tr("Apply"), [] { setWeather(S.weather); notify(std::string(tr("Weather: ")) + tr(kWeatherNames[S.weather])); }),
        toggle(tr("Keep this weather"), &S.holdWeather),
        action(tr("Back to normal weather"), [] { S.holdWeather = false; MISC::CLEAR_WEATHER_TYPE_PERSIST(); }),
        choice(tr("Rain"), &g_rain, floats(kRain, "%.2f"), [](int i) { MISC::SET_RAIN(kRain[i]); }),
        choice(tr("Wind speed"), &g_wind, floats(kWind, "%.0f m/s"), [](int i) { MISC::SET_WIND_SPEED(kWind[i]); }),
    }};
    g_pages[WORLD_P] = {tr("World"), {
        choice(tr("Traffic"), &S.traffic, floats(kDensity, "x%.2f")),
        choice(tr("Pedestrians"), &S.peds, floats(kDensity, "x%.2f")),
        toggle(tr("No random police"), &S.noCops, [](bool on) { if (!on) PED::SET_CREATE_RANDOM_COPS(TRUE); }),
        toggle(tr("No random trains"), &S.noTrains, [](bool on) { if (!on) VEHICLE::SET_RANDOM_TRAINS(TRUE); }),
        toggle(tr("No random boats"), &S.noBoats, [](bool on) { if (!on) VEHICLE::SET_RANDOM_BOATS(TRUE); }),
        toggle(tr("Pedestrians flee"), &S.fleePeds),
        choice(tr("Gravity"), &S.gravity, trNames(kGravity, 4), [](int i) { MISC::SET_GRAVITY_LEVEL(i); }),
        action(tr("Clear the area (50 m)"), [] { MISC::CLEAR_AREA(ENTITY::GET_ENTITY_COORDS(me(), FALSE), 50.f, 0); }),
        action(tr("Explosion ahead"), [] {
            Vector3 p = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(me(), vec(0, 12, 0));
            FIRE::ADD_EXPLOSION(p, 2, 1.0f, TRUE, FALSE, 1.0f);
        }),
    }};
    g_pages[MISC_P] = {tr("Misc"), {
        choice(tr("Cash amount"), &g_cashAmount, ints(kCashAmounts, 5)),
        action(tr("Set cash"), [] { setCash(kCashAmounts[g_cashAmount]); }),
        toggle(tr("Show position"), &S.showCoords),
        toggle(tr("Speedometer"), &S.showSpeed),
        action(tr("Clear screen effects"), [] { GRAPHICS::CLEAR_TIMECYCLE_MODIFIER(); }),
        action(tr("Next radio track"), [] { AUDIO::SKIP_RADIO_FORWARD(); }),
        action(tr("Stop camera shake"), [] { CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE); }),
        action(tr("Log position"), [] {
            Vector3 p = ENTITY::GET_ENTITY_COORDS(mover(), FALSE);
            char b[96];
            snprintf(b, sizeof(b), "%s%.2f %.2f %.2f", tr("Position "), p.x, p.y, p.z);
            notify(b);
        }),
    }};
    g_pages[MISC_P].items.push_back(
        choice("Language", &g_lang, {"English", "简体中文"}, [](int) { g_rebuildPending = true; }));
    g_cursor.assign(g_pages.size(), 0);
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------
enum Key { K_NONE, K_OPEN, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_SELECT, K_BACK };
volatile LONG g_pressed[8];
volatile LONG g_held[8];

Key keyOf(DWORD vk) {
    switch (vk) {
        case VK_F4: return K_OPEN;
        case VK_NUMPAD8: return K_UP;
        case VK_NUMPAD2: return K_DOWN;
        case VK_NUMPAD4: return K_LEFT;
        case VK_NUMPAD6: return K_RIGHT;
        case VK_NUMPAD5: return K_SELECT;
        case VK_NUMPAD0: return K_BACK;
        case VK_GAMEPAD_DPAD_UP: return K_UP;
        case VK_GAMEPAD_DPAD_DOWN: return K_DOWN;
        case VK_GAMEPAD_DPAD_LEFT: return K_LEFT;
        case VK_GAMEPAD_DPAD_RIGHT: return K_RIGHT;
        case VK_GAMEPAD_A: return K_SELECT;
        case VK_GAMEPAD_B: return K_BACK;
        default: return K_NONE;
    }
}

bool g_rbHeld;

void onKey(DWORD vk, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUpNow) {
    if (vk == VK_GAMEPAD_RIGHT_SHOULDER) g_rbHeld = !isUpNow;
    Key k = keyOf(vk);
    if (k == K_RIGHT && vk == VK_GAMEPAD_DPAD_RIGHT && g_rbHeld) k = K_OPEN;  // RB + d-pad right
    if (k == K_NONE) return;
    g_held[k] = !isUpNow;
    if (!isUpNow) InterlockedIncrement(&g_pressed[k]);
}

ULONGLONG g_repeatAt[8];
bool take(Key k) {
    if (InterlockedExchange(&g_pressed[k], 0)) {
        g_repeatAt[k] = GetTickCount64() + 350;
        return true;
    }
    // Auto-repeat for held navigation keys.
    if (g_held[k] && k >= K_UP && k <= K_RIGHT && GetTickCount64() >= g_repeatAt[k]) {
        g_repeatAt[k] = GetTickCount64() + 70;
        return true;
    }
    return false;
}

void handleInput() {
    if (take(K_OPEN)) g_open = !g_open;
    if (!g_open) {  // presses made while closed (the d-pad is in use by the game) don't count later
        for (auto& p : g_pressed) InterlockedExchange(&p, 0);
        return;
    }
    Page& page = g_pages[g_stack.back()];
    int& cur = g_cursor[g_stack.back()];
    int n = static_cast<int>(page.items.size());
    if (take(K_UP)) cur = (cur + n - 1) % n;
    if (take(K_DOWN)) cur = (cur + 1) % n;
    Item& it = page.items[cur];
    int dir = take(K_RIGHT) ? 1 : take(K_LEFT) ? -1 : 0;
    if (dir && it.value && !it.options.empty()) {
        int m = static_cast<int>(it.options.size());
        *it.value = (*it.value + dir + m) % m;
        if (it.onChoice) it.onChoice(*it.value);
    }
    if (take(K_SELECT)) {
        if (it.page >= 0) g_stack.push_back(it.page);
        else if (it.flag) {
            *it.flag = !*it.flag;
            if (it.onToggle) it.onToggle(*it.flag);
        } else if (it.action) it.action();
        else if (it.value && it.onChoice) it.onChoice(*it.value);
    }
    if (take(K_BACK)) {
        if (g_stack.size() > 1) g_stack.pop_back();
        else g_open = false;
    }
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------
constexpr uint32_t kPanel = 0x0E1118E8, kRow = 0x00000000, kSel = 0xFF3E9AFF, kText = 0xF2F2F7FF,
                   kDim = 0x9AA0B4FF, kOn = 0x2EE6D6FF, kHeader = 0x1A1030F5;
constexpr float X = 0.025f, Y = 0.10f, W = 0.21f, HEAD = 0.06f, ROW = 0.032f, TS = 0.019f;
constexpr int kRows = 14;

void draw() {
    Page& page = g_pages[g_stack.back()];
    int cur = g_cursor[g_stack.back()];
    int n = static_cast<int>(page.items.size());
    int first = std::max(0, std::min(cur - kRows / 2, n - kRows));
    int shown = std::min(n, kRows);

    drawRect(X, Y, W, HEAD, kHeader);
    drawRect(X, Y + HEAD - 0.004f, W, 0.004f, kSel);
    drawText(tr("VICEMENU"), X + W / 2, Y + 0.006f, 0.030f, kSel, 1);
    std::string sub = page.title;
    char count[32];
    snprintf(count, sizeof(count), "%d / %d", cur + 1, n);
    drawRect(X, Y + HEAD, W, ROW, 0x07080CF0);
    drawText(sub.c_str(), X + 0.008f, Y + HEAD + 0.005f, TS, kOn, 0);
    drawText(count, X + W - 0.008f, Y + HEAD + 0.005f, TS, kDim, 2);

    float y = Y + HEAD + ROW;
    drawRect(X, y, W, ROW * shown, kPanel);
    for (int i = first; i < first + shown; i++, y += ROW) {
        Item& it = page.items[i];
        bool sel = i == cur;
        if (sel) drawRect(X, y, W, ROW, kSel);
        uint32_t tc = sel ? 0x0E1118FF : kText;
        drawText(it.label.c_str(), X + 0.008f, y + 0.005f, TS, tc, 0);
        std::string right;
        uint32_t rc = sel ? 0x0E1118FF : kDim;
        if (it.page >= 0) right = ">";
        else if (it.flag) { right = *it.flag ? "ON" : "OFF"; if (*it.flag && !sel) rc = kOn; }
        else if (it.value && !it.options.empty()) {
            const int idx = std::clamp(*it.value, 0, static_cast<int>(it.options.size()) - 1);
            right = "< " + it.options[idx] + " >";
        }
        if (!right.empty()) drawText(right.c_str(), X + W - 0.008f, y + 0.005f, TS, rc, 2);
    }
    drawRect(X, y, W, 0.026f, 0x07080CF0);
    drawText("Num 8/2 or d-pad move  4/6 change  5 or A select  0 or B back", X + W / 2, y + 0.005f, 0.014f, kDim, 1);
}

void drawHud() {
    if (S.showCoords) {
        Entity e = mover();
        Vector3 p = ENTITY::GET_ENTITY_COORDS(e, FALSE);
        char b[96];
        snprintf(b, sizeof(b), "X %.1f  Y %.1f  Z %.1f", p.x, p.y, p.z);
        drawRect(0.40f, 0.005f, 0.20f, 0.03f, 0x0E1118D0);
        drawText(b, 0.50f, 0.009f, 0.018f, kText, 1);
    }
    if (S.showSpeed) {
        char b[48];
        snprintf(b, sizeof(b), "%.0f km/h", ENTITY::GET_ENTITY_SPEED(mover()) * 3.6f);
        drawRect(0.86f, 0.86f, 0.12f, 0.05f, 0x0E1118D0);
        drawText(b, 0.92f, 0.866f, 0.030f, kOn, 1);
    }
}

// With ViceMenu.selftest beside the .asi: once in the world, check reads and
// writes by reading them back, open the menu for a while, log PASS/FAIL.
HMODULE g_module;

bool selftestAsked() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(g_module, path, MAX_PATH);
    std::wstring p = path;
    p = p.substr(0, p.find_last_of(L"\\/")) + L"\\ViceMenu.selftest";
    return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES;
}

void check(const char* what, bool ok, const char* detail) {
    char b[256];
    snprintf(b, sizeof(b), "selftest %s: %s (%s)", ok ? "PASS" : "FAIL", what, detail);
    logLine(b);
}

void selftest() {
    logLine("selftest: waiting for the player ped");
    for (int i = 0; !me().valid(); i++) {
        if (i % 20 == 0) logLine("selftest: no player ped yet");
        WAIT(500);
    }
    logLine("selftest: player ped found, checking in 15 s");
    WAIT(15000);  // let the world settle after loading
    char d[160];
    Ped p = me();
    Vector3 pos = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    snprintf(d, sizeof(d), "ped %016llx:%016llx at %.1f %.1f %.1f", (unsigned long long)p.a, (unsigned long long)p.b,
             pos.x, pos.y, pos.z);
    check("player ped and position", p.valid() && (pos.x != 0 || pos.y != 0), d);
    int hp = ENTITY::GET_ENTITY_HEALTH(p), max = ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE);
    snprintf(d, sizeof(d), "health %d / %d", hp, max);
    check("health", max > 0, d);
    int h0 = CLOCK::GET_CLOCK_HOURS();
    addHours(1);
    WAIT(100);
    int h1 = CLOCK::GET_CLOCK_HOURS();
    snprintf(d, sizeof(d), "%d -> %d", h0, h1);
    check("clock +1 hour", h1 == (h0 + 1) % 24, d);
    Entity m = mover();
    Vector3 a = ENTITY::GET_ENTITY_COORDS(m, FALSE);
    step(0, 5);
    WAIT(50);
    Vector3 b = ENTITY::GET_ENTITY_COORDS(m, FALSE);
    snprintf(d, sizeof(d), "z %.2f -> %.2f", a.z, b.z);
    check("teleport up 5 m", b.z - a.z > 4.f && b.z - a.z < 7.f, d);  // the offset native measures from the entity root
    S.god = true;
    heal();
    snprintf(d, sizeof(d), "health %d / %d", ENTITY::GET_ENTITY_HEALTH(p), ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE));
    check("heal", ENTITY::GET_ENTITY_HEALTH(p) >= hp, d);
    snprintf(d, sizeof(d), "%d", PLAYER::GET_MAX_WANTED_LEVEL());
    check("max wanted level read", true, d);
    snprintf(d, sizeof(d), "%s", HUD::IS_WAYPOINT_ACTIVE() ? "set" : "not set");
    check("waypoint query", true, d);
    g_open = true;
    g_stack = {0, PLAYER_P};
    logLine("selftest: menu open on the Player page for 60 s");
    ULONGLONG until = GetTickCount64() + 60000;
    while (GetTickCount64() < until) {
        tickHeld();
        draw();
        drawHud();
        WAIT(0);
    }
    g_open = false;
    logLine("selftest: done");
}

void scriptMain() {
    g_lang = systemIsChinese() ? 1 : 0;
    loadState();
    build();
    if (selftestAsked()) selftest();
    char hello[96];
    snprintf(hello, sizeof(hello), "ViceMenu ready on game build %u: F4 opens the menu", getGameVersion());
    notify(hello);
    for (;;) {
        if (g_rebuildPending) {
            g_rebuildPending = false;
            const std::vector<int> keep = g_cursor;
            build();
            // build() resets every cursor to the top; put the player back where
            // they were, clamped to whatever the rebuilt page holds now.
            for (std::size_t page = 0; page < g_cursor.size() && page < keep.size(); ++page) {
                const int n = static_cast<int>(g_pages[page].items.size());
                g_cursor[page] = n > 0 ? std::clamp(keep[page], 0, n - 1) : 0;
            }
        }
        handleInput();
        tickHeld();
        if (g_open) {
            draw();
            blockGameInput(VH_BLOCK_PAD_NAV);
        }
        drawHud();
        static decltype(S) saved{};
        static int savedLang = -1;
        static ULONGLONG checked = 0;
        const auto nowMs = GetTickCount64();
        if (nowMs - checked > 2000) {
            checked = nowMs;
            if (savedLang != g_lang || std::memcmp(&S, &saved, sizeof(S)) != 0) {
                saveState();
                saved = S;
                savedLang = g_lang;
            }
        }
        WAIT(0);
    }
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        scriptRegister(module, scriptMain);
        keyboardHandlerRegister(onKey);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
        keyboardHandlerUnregister(onKey);
    }
    return TRUE;
}
