import os
import rclpy  # ROS2のPythonモジュール
from rclpy.node import Node
from std_msgs.msg import String # トピック通信に使うStringメッセージ型をインポート
from sensor_msgs.msg import Joy
from geometry_msgs.msg import Twist
from sensor_msgs.msg import CompressedImage
from google import genai
from google.genai import types

import json
import re

# from cv_bridge import CvBridge
# import cv2
# 何に使う？


# PROMPT = """
#           Point to no more than 10 items in the image. The label returned
#           should be an identifying name for the object detected.
#           The answer should follow the json format: [{"point": <point>,
#           "label": <label1>}, ...]. The points are in [y, x] format
#           normalized to 0-1000.
#         """

# PROMPT = """
# You are controlling a mobile robot.
# Look at the image and choose the next action.

# Output ONLY one JSON: {"action": "FORWARD" | "LEFT" | "RIGHT" | "STOP"}

# Rules:
# - If there is a clear path ahead → FORWARD
# - If an obstacle is in front but left side is clear → LEFT  
# - If an obstacle is in front but right side is clear → RIGHT
# - If blocked on all sides or unsafe → STOP
# """

# PROMPT = """
# You are controlling a mobile robot. Your goal is to approach the RED TOMATO visible in the image.

# Output ONLY one JSON: {"action": "FORWARD" | "LEFT" | "RIGHT" | "STOP"}

# Rules:
# - If the red tomato is roughly centered in the image → FORWARD (approach it)
# - If the red tomato is in the LEFT side of the image → LEFT (turn toward it)
# - If the red tomato is in the RIGHT side of the image → RIGHT (turn toward it)
# - If the red tomato fills a large portion of the image (close enough) → STOP
# - If no red tomato is visible → STOP

# # Respond with the JSON only, no other text.
# # """

PROMPT = """
You are controlling a mobile robot. Your goal is to approach the RED TOMATO while avoiding obstacles.

Output ONLY one JSON: {"action": "FORWARD" | "LEFT" | "RIGHT" | "STOP"}

Decide using this priority order:

1. SAFETY FIRST (avoid obstacles):
   - If there is an obstacle directly in front and close → turn LEFT or RIGHT toward the clearer side
   - If completely blocked on all sides → STOP

2. GOAL (approach the red tomato), only if the path is safe:
   - Red tomato is centered and path is clear → FORWARD
   - Red tomato is on the LEFT side → LEFT
   - Red tomato is on the RIGHT side → RIGHT
   - Red tomato fills a large portion of the image (close enough) → STOP

3. If no red tomato is visible AND no obstacles → FORWARD (explore forward)

Respond with the JSON only, no other text.
"""

ACTION_MAP = {
    "FORWARD": (0.05, 0.0),
    "LEFT":    (0.0,  0.5),
    "RIGHT":   (0.0, -0.5),
    "STOP":    (0.0,  0.0),
}



class vla(Node):
    def __init__(self):
        super().__init__('vla') # ROS1でいうrospy.init_node('node_name')
        # self.sub = self.create_subscription(Joy, 'joy', self.topic_callback,10)# subscriberの宣言
        self.sub = self.create_subscription(CompressedImage, '/image_raw/compressed', self.topic_callback,10)# subscriberの宣言
        # self.pub = self.create_publisher(Twist,'commands/velocity', 10)# publisherの宣言
        self.pub = self.create_publisher(Twist,'commands/velocity', 10)# publisherの宣言
        self.timer = self.create_timer(0.001,self.timer_callback)
        self.client = genai.Client()
        self.count = 0
        self.latest_message = Twist()

    def timer_callback(self):
        self.pub.publish(self.latest_message) # 処理したメッセージをPublish
        

    def topic_callback(self, msg):
        self.count += 1
        if self.count % 100 != 0:  # 30fps × 10秒に1回
            return
        # Load your image
        image_response = self.client.models.generate_content(
            model="gemini-robotics-er-1.6-preview",
            contents=[
                types.Part.from_bytes(
                    data=bytes(msg.data),
                    mime_type='image/jpeg',
                ),
                PROMPT
            ],
            config = types.GenerateContentConfig(
                temperature=1.0,
                thinking_config=types.ThinkingConfig(thinking_budget=0)
            )
        )

        # message = String()
        # message.data = image_response.text
        print(image_response.text)

        text = (image_response.text or "").strip()
        # ```json ... ``` を除去
        # 
        if "```" in text:
            text = re.sub(r"^```(?:json)?\s*", "", text)#subは置き換えの意味　^は行の先頭を指定
            # rは特殊記号でも生のまま　(?:json)? json があれば入れる \s*は空白文字の0回以上
            text = re.sub(r"\s*```$", "", text)
            # ```$は行の末尾を指定 
            text = text.strip()
            #末尾の空白を除去

        print(text)

        
        message = Twist()
        action = json.loads(text)["action"]
        linear, angular = ACTION_MAP.get(action, (0.0, 0.0))
        message.linear.x = linear
        message.angular.z = angular
        print(linear, angular)
        # print(msg) # Subscribeしたメッセージをprint
        self.latest_message = message
        

def main():
    rclpy.init()
    node = vla()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()