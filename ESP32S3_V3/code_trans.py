text = "检测时间:"
text1 = "装置状态：急停键被按下"
text2 = "毫秒"

text3 = "校验状态:分位A1开路 合位BC闭合"
text4 = "校验状态:分位B1开路 合位AC闭合"
text5 = "校验状态:分位C1开路 合位AB闭合"
text6 = "校验状态:分位A2开路 合位BC闭合"
text7 = "校验状态:分位B2开路 合位AC闭合"
text8 = "校验状态:分位C2开路 合位AB闭合"
text9 = "校验状态:分位A1B1开路 合位C闭合"
text10 = "校验状态:分位A1C1开路 合位B闭合"
text11 = "校验状态:分位B1C1开路 合位A闭合"
text12 = "校验状态:分位A2B2开路 合位C闭合"
text13 = "校验状态:分位A2C2开路 合位B闭合"
text14 = "校验状态:分位B2C2开路 合位A闭合"

gb2312_bytes = text2.encode('gb2312')
print(",".join([f"0x{b:02X}" for b in gb2312_bytes]))
