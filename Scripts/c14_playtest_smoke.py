# Anjiao · 最小玩测入口批（第五十九批）· PIE 全链冒烟（编辑器内执行，经 mcp_call.py）。
# [玩测脚手架] 经真实 UI 按钮 + 输入注入走 创建→移动→攻击→采集→休息→存档读档；读权威状态验证。
# 时序口径：inject_action 排队单帧，Python 调用期间世界不 tick ⇒ 注入与读取分次调用，
#   每次 inject 后 sleep 让帧间世界 tick 处理（后台节流已禁，max tick rate 60）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c14_playtest_smoke.py
import unreal
import json
import time

WORLD_PATH = "/Game/Maps/UEDPIE_0_M_Principal.M_Principal"
CELL = 200.0


def find_menu_tree():
    for obj in unreal.ObjectIterator(unreal.UserWidget):
        fn = obj.get_full_name()
        if "Default__" not in fn and "AnjiaoMenuWidget" in fn:
            return obj.get_path_name() + ".WidgetTree"
    return None


MENU_TREE = find_menu_tree()


def world():
    return unreal.load_object(None, WORLD_PATH)


def pawns():
    return unreal.GameplayStatics.get_all_actors_of_class(world(), unreal.AnjiaoCharacterPawn)


def dummies():
    return unreal.GameplayStatics.get_all_actors_of_class(world(), unreal.AnjiaoPlaytestDummy)


def click(button_name):
    if MENU_TREE is None:
        print("MENU_TREE_NONE")
        return False
    btn = unreal.load_object(None, MENU_TREE + "." + button_name)
    if btn is None:
        print("BUTTON_MISSING:", button_name)
        return False
    btn.on_clicked.broadcast()
    return True


def tick(seconds):
    time.sleep(seconds)


def pawn_loc():
    ps = pawns()
    if not ps:
        return None
    loc = ps[0].get_actor_location()
    return (round(loc.x, 1), round(loc.y, 1), round(loc.z, 1))


def pawn_cell():
    loc = pawn_loc()
    if loc is None:
        return None
    import math
    return (math.floor(loc[0] / CELL), math.floor(loc[1] / CELL))


def dummy_hp():
    ds = dummies()
    if not ds:
        return None
    res = json.loads(unreal.PIEActorService.call_function(
        "server", ds[0].get_path_name() + ".Damageable", "PlaytestReadHp", "{}"))
    if res.get("success"):
        return res.get("return")
    return None


def inject(action, x=1.0, y=0.0):
    r = unreal.InputService.inject_action(action, x, y, 0.0, -1)
    return json.loads(r) if isinstance(r, str) else r


def move_axis(x, y, frames):
    # 单帧注入累积位移：每帧 inject 后 sleep 让世界中转处理。
    for _ in range(frames):
        inject("/Game/Input/IA_Move", x, y)
        tick(0.12)


def move_to_cell(tx, ty, max_steps=40):
    # 逐帧逼近目标格中心（每帧约 133cm；按当前格与目标格差定向）。
    for _ in range(max_steps):
        cx, cy = pawn_cell()
        if cx == tx and cy == ty:
            return True
        dx = 1.0 if tx > cx else (-1.0 if tx < cx else 0.0)
        dy = 1.0 if ty > cy else (-1.0 if ty < cy else 0.0)
        # 优先对齐误差大的轴；同格即停。
        move_axis(dx, dy, 1)
    cx, cy = pawn_cell()
    return cx == tx and cy == ty


print("DEBUG MENU_TREE:", MENU_TREE)

# ---- 第 1 步：创建 ----
print("STEP1_CREATE:", click("PlaytestCreateBtn"))
tick(1.5)
print("STEP1_PAWN:", pawn_loc(), "DUMMY_HP:", dummy_hp())

# ---- 第 2 步：移动（+X 前进数帧） ----
loc_before = pawn_loc()
move_axis(1.0, 0.0, 4)
tick(0.3)
loc_after = pawn_loc()
print("STEP2_MOVE before:", loc_before, "after:", loc_after, "moved:", loc_before != loc_after)

# ---- 第 3 步：攻击（IA_Attack 注入多次；假人 HP 应下降） ----
hp_before = dummy_hp()
for i in range(8):
    inject("/Game/Input/IA_Attack")
    tick(0.4)
hp_after = dummy_hp()
print("STEP3_ATTACK dummy_hp before:", hp_before, "after:", hp_after, "damaged:", (hp_before or 0) > (hp_after or 0))

# ---- 第 4 步：采集（走到采集点格 (2,1) 按 E） ----
reached = move_to_cell(2, 1)
print("STEP4_GATHER reached_cell(2,1):", reached, "pawn_cell:", pawn_cell(), "pawn_loc:", pawn_loc())
print("STEP4_GATHER inject:", inject("/Game/Input/IA_Gather"))
tick(1.0)

# ---- 第 5 步：休息（短休按钮） ----
print("STEP5_SHORT_REST:", click("PlaytestShortRestBtn"))
tick(1.0)

# ---- 第 6 步：存档（手动存档按钮） ----
print("STEP6_SAVE:", click("PlaytestSaveBtn"))
tick(1.5)

# ---- 第 7 步：读档（最近槽按钮） ----
print("STEP7_LOAD:", click("PlaytestLoadBtn"))
tick(1.5)
print("STEP7_PAWN after load:", pawn_loc(), "DUMMY_HP:", dummy_hp())
print("SMOKE_DONE")