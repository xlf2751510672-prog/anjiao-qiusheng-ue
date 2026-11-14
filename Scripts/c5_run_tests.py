# C5 跑自动化判据：禁用后台节流 → RunTests → 轮询完成 → 读结果。
import unreal
import time

# 禁用编辑器后台节流（确保测试所需的交互帧率）。
unreal.SystemLibrary.execute_console_command(None, "t.IdleWhenNotForeground 0")
unreal.SystemLibrary.execute_console_command(None, "t.MaxFPS 60")
unreal.SystemLibrary.execute_console_command(None, "Automation RunTests Anjiao")
print("[C5] 已提交 RunTests（节流已禁用）")

# 轮询完成（最多 180 秒）。
done = False
for i in range(180):
    time.sleep(1)
    if not unreal.AutomationLibrary.are_automated_tests_running():
        # 再等 2 秒确认不是间隙误判。
        time.sleep(2)
        if not unreal.AutomationLibrary.are_automated_tests_running():
            print("[C5] 测试运行结束（约 %d 秒）" % (i + 1))
            done = True
            break
if not done:
    print("[C5] 警告：180 秒仍未结束")