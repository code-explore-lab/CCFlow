## 转码命令
# 1. 探测
ffprobe -v error -pretty -show_format -show_streams test.mp4
# 2. 转 HEVC
ffmpeg -i test.mp4 -c:v libx265 -crf 28 -c:a aac out_hevc.mp4
# 3. 截图
# 快速：取最近关键帧（-ss 在 -i 前，速度快）
ffmpeg -ss 2 -i test.mp4 -frames:v 1 frame_2s_key.jpg
# 精确：解码到第 2 秒（更准，适合取证）
ffmpeg -i test.mp4 -ss 2 -frames:v 1 frame_2s.jpg
