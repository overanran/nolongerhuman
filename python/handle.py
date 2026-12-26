import serial
import vgamepad as vg
import time

# ==========================================
# 1. 参数配置区（请根据实际情况修改）
# ==========================================
COM_PORT = 'COM3'       # ★ 改成你电脑上实际的 COM 端口号！
BAUD_RATE = 115200

# 摇杆物理参数
X_CENTER = 2007
Y_CENTER = 2009
MAX_VAL = 4096

# 死区（防止摇杆漂移）
DEADZONE = 60 

# ==========================================
# 2. 连接串口与创建虚拟手柄
# ==========================================
try:
    ser = serial.Serial(COM_PORT, BAUD_RATE, timeout=1)
    print(f"成功连接到串口 {COM_PORT}!")
except Exception as e:
    print(f"串口打开失败，请检查COM口是否被占用: {e}")
    exit()

# 创建虚拟 Xbox 360 手柄
gamepad = vg.VX360Gamepad()
print("虚拟 Xbox 手柄已创建！")

# ==========================================
# 3. 核心数学函数：将 0~4095 映射为 -1.0~1.0
# ==========================================
def map_axis(raw_val, center_val):
    if abs(raw_val - center_val) <= DEADZONE:
        return 0.0  # 在死区内，视为没动
    
    if raw_val > center_val:
        span = MAX_VAL - center_val
        return (raw_val - center_val) / span
    else:
        span = center_val - 0
        return (raw_val - center_val) / span

# ==========================================
# 4. 主循环
# ==========================================
while True:
    try:
        # 读取单片机发送的一行数据，去除首尾空白和换行符
        line = ser.readline().decode('utf-8', errors='ignore').strip()
        if not line:
            continue
            
        # 按逗号拆分数据
        parts = line.split(',')
        if len(parts) != 7:
            continue
            
        x1_raw = int(parts[0])
        y1_raw = int(parts[1])
        x2_raw = int(parts[2])
        y2_raw = int(parts[3])
        btn1 = int(parts[4])
        btn2 = int(parts[5])
        btn3 = int(parts[6])

        # 计算真实物理摇杆的比例值 (-1.0 ~ 1.0)
        real_x1 = map_axis(x1_raw, 2010)
        real_y1 = map_axis(y1_raw, 2005)
        real_x2 = map_axis(x2_raw, 2023)
        real_y2 = map_axis(y2_raw, 2018)
        
        virtual_x1 = real_x1
        virtual_y1 = real_y1 
        virtual_x2 = real_x2
        virtual_y2 = real_y2
        # 将数值喂给虚拟手柄左摇杆
        gamepad.left_joystick_float(x_value_float=virtual_x1, y_value_float=virtual_y1)
        gamepad.right_joystick_float(x_value_float=virtual_x2, y_value_float=virtual_y2)
        # ==========================================
        # 5. 按键映射逻辑
        # ==========================================
        # 每次循环先把 A, B, X, Y 全部松开，防止按键卡死
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_A)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_B)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_X)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_Y)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_UP)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_DOWN)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_LEFT)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_RIGHT)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_LEFT_SHOULDER)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_RIGHT_SHOULDER)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_START)
        gamepad.release_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_BACK)
        gamepad.left_trigger_float(value_float=0.0)
        gamepad.right_trigger_float(value_float=0.0)
        # 根据单片机传来的数值按下对应的键
        if btn1 == 1:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_A)
        if btn1 == 2:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_B)
        if btn1 == 3:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_X)
        if btn1 == 4:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_Y)
        if btn2 == 5:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_UP)
        if btn2 == 6:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_DOWN)
        if btn2 == 7:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_LEFT)
        if btn2 == 8:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_DPAD_RIGHT)
        if btn3 == 9:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_RIGHT_SHOULDER)
        if btn3 == 10:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_LEFT_SHOULDER)
        if btn3 == 11:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_START)
        if btn3 == 12:
            gamepad.press_button(button=vg.XUSB_BUTTON.XUSB_GAMEPAD_BACK)
        if btn3 == 13:
            gamepad.right_trigger_float(value_float=1.0)
        if btn3 == 14:
            gamepad.left_trigger_float(value_float=1.0)
        # 提交更新给 Windows 系统
        gamepad.update()
        
    except KeyboardInterrupt:
        print("程序已手动停止")
        break
    except Exception:
        # 忽略偶尔的数据解析错误（比如串口毛刺导致的半截数据）
        pass 

# 程序退出时关闭串口
ser.close()