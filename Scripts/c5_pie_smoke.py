# C5 PIE 冒烟：启动 PIE 验证装配根（空表 ⛔OPEN-0008 启动断言是契约正确行为，同 C3/C4）。
import unreal
import time

# 经编辑器 PIE 启动（M_Principal 是默认地图）。
unreal.SystemLibrary.execute_console_command(None, "t.IdleWhenNotForeground 0")
settings = unreal.EditorLevelLibrary.get_editor_world()
print("[C5] 当前编辑器世界 = %s" % (settings.get_name() if settings else "None"))

# 启动 PIE（异步）。
unreal.EditorLevelLibrary.editor_play_simulate()
print("[C5] 已请求 PIE simulate")
time.sleep(3)
print("[C5] PIE 请求完成（结果见日志：装配根绑定 / 空表启动断言）")