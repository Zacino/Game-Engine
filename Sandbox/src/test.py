import requests 
import base64 
import json 
import cv2 
import numpy as np 

# === 基础配置 === 
OLLAMA_URL = "http://10.129.59.136:11434/api/generate" 
# 你的ollama服务地址 
MODEL = "qwen2.5vl:7b" 
IMAGE_PATH = "D:/BaiduNetdiskDownload/Qwen2.5-VL-main/Qwen2.5-VL-main/cookbooks/assets/spatial_understanding/cakes.png" 
# 输入图片路径 
OUT_PATH = "D:/BaiduNetdiskDownload/Qwen2.5-VL-main/Qwen2.5-VL-main/cookbooks/assets/spatial_understanding/cakes_detected.png" 
# 输出结果图 
# # === 1. 读取并编码图片 === 
with open(IMAGE_PATH, "rb") as f: 
    image_b64 = base64.b64encode(f.read()).decode("utf-8") 

# === 2. 构造请求payload === 
payload = { 
    "model": MODEL, 
    "prompt": "请仔细识别图片中的每一个小蛋糕，并为每个蛋糕画出精确的检测框。要求：\n1. 每个蛋糕只能有一个检测框\n2. 检测框要紧密贴合蛋糕边缘，不要遗漏也不要超出\n3. 确保所有可见的蛋糕都被识别\n4. 返回格式为JSON数组，每个对象包含bbox_2d和label字段", 
    "images": [image_b64], 
    "stream": False, 
    "temperature": 0.1, 
    "top_k": 50, 
    "top_p": 0.9, 
    } 
# === 3. 调用 Ollama 接口 === 
resp = requests.post(OLLAMA_URL, json=payload, timeout=180) 
if resp.status_code != 200: 
    print("❌ 请求失败:", resp.status_code, resp.text) 
    exit() 

result_text = resp.json()["response"] 
print("模型原始输出：\n", result_text) 

# === 4. 尝试提取JSON内容 === 
try: # 找到第一个[和最后一个]之间的内容 
    start_idx = result_text.find("[") 
    end_idx = result_text.rfind("]") 
    if start_idx == -1 or end_idx == -1: 
        raise ValueError("未找到有效的JSON数组") 
    json_str = result_text[start_idx:end_idx + 1] 
    objects = json.loads(json_str) 
    print(f"成功解析到 {len(objects)} 个蛋糕") 
except Exception as e: 
    print("⚠️ JSON解析失败：", e) 
    objects = [] 

# === 5. 画框显示 === 
image = cv2.imread(IMAGE_PATH) 
# 确保图像加载成功 
if image is None: 
    print("❌ 无法读取图像文件") 
    exit() 
# 设置不同的颜色用于不同蛋糕 
colors = [ 
    (0, 255, 0), # 绿色 
    (0, 0, 255), # 红色 
    (255, 0, 0), # 蓝色 
    (255, 255, 0), # 青色 
    (255, 0, 255), # 品红 
    (0, 255, 255), # 黄色 
    ] 
for i, obj in enumerate(objects): # 检查是否有边界框数据 
    if "bbox_2d" not in obj: 
        print("⚠️ 对象缺少 bbox_2d 字段:", obj) 
        continue 
    bbox = obj["bbox_2d"] 
    label = obj.get("label", "蛋糕") 

    x1, y1, x2, y2 = bbox 
    if x1 >= x2 or y1 >= y2: 
        print("⚠️ 边界框坐标无效:", bbox) 
        continue # 使用预设的颜色 color = colors[i % len(colors)] # 画矩形框 cv2.rectangle(image, (x1, y1), (x2, y2), color, 2) # 添加标签文本 cv2.putText(image, label, (x1, y1 - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, color, 1, cv2.LINE_AA) # 保存结果图像 success = cv2.imwrite(OUT_PATH, image) if success: print(f"\n✅ 已保存识别结果: {OUT_PATH}") else: print(f"\n❌ 保存图像失败: {OUT_PATH}")