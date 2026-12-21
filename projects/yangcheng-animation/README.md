# 寻影广州 · 羊城入画

**心随影动　奔赴山海**

月亮在广州圆上方，光从环的内沿转到外沿。圆环下半部松开，第一笔卧钩落在江上。镜头沿岸向右滑过，穿过广州塔，最后在海心沙的帆影前退回远景。

八组建筑按这句话的字序排布。广州塔保留在两句之间。建筑采用独立绘制的三维几何体，比例、间距、朝向和局部结构都为画面做了取舍。片中的滨水长卷是虚构的，无法从珠江上的某一处同时看到这样的排列。

## 地标与笔画

表内的链接是建筑造型参考。八组近景和动画均由工程渲染，成片没有使用实景照片。起笔帧从 0 开始计数，按每秒 60 帧换算。

| 字 | 原型 | 起笔帧 | 秒 | 动作 | 几何文件 |
| --- | --- | ---: | ---: | --- | --- |
| 心 | [广州圆大厦](https://www.designingbuildings.co.uk/Guangzhou_Circle) | 125 | 2.08 | 内外金环分成四段，下面最长的一段弯成卧钩 | west.h |
| 随 | [粤海关大厦旧址](https://www.prdculture.org.cn/ygawlzxw/wzwhycr/202512/3728cf0924574df1891a1ae9f7d470c2.shtml) | 250 | 4.17 | 钟面缩成点，长廊拐弯挑出走之底，右侧窗洞留下两处空白 | west.h |
| 影 | [广州大剧院](https://www.gcpo.com.cn/gcpo/xxgk_gcgk_gzgjy/201907/2b52459cdbc74779b7cc1a442571b3fd.shtml) | 376 | 6.27 | 大砾石的顶面和窗面叠出「景」，小砾石分出三撇 | opera.h |
| 动 | 珠江新城[西塔](https://wilkinsoneyre.com/projects/guangzhou-international-finance-center)和[东塔](https://www.d-arts.cn/article/article_info/key/MTIwMzU1NDE4MzmD33mqsKyscw.html) | 501 | 8.35 | 西塔的菱格立面分出「云」，东塔退台轮廓折成「力」 | opera.h |
| 奔 | [中山纪念堂](https://www.yuexiu.gov.cn/zjyx/yxjd/gzjdgms/content/post_8659223.html) | 639 | 10.65 | 蓝瓦八角顶向外扬，红柱与台阶支起下面的横竖 | axis.h |
| 赴 | [猎德大桥](https://huacheng.gz-cmc.com/pages/2023/05/10/d10142c076bf49ffa655c89481cf792b.html) | 764 | 12.73 | 悬索收拢，桥面向右伸长，贝壳形桥塔化为右侧竖画 | east.h |
| 山 | [镇海楼](https://www.gzsqw.org.cn/c/sdfzpc/ycls/2403.jhtml) | 892 | 14.87 | 五层飞檐次第发亮，屋脊抬起，两侧退成低峰，基座连笔 | axis.h |
| 海 | [海心沙亚运帆屏](https://news.sina.cn/sa/2013-03-21/detail-ikmxzfmk1902592.d.html?vt=4) | 1020 | 17.00 | 左边一帆分出三点，右边三帆的波纹连成横画 | east.h |

## 文件

- `letters` 收录十张透明底 SVG，包括金线、墨线两种整句和八个单字。可以在矢量软件中直接调整线条。
- `stills` 收录 26 张 4K 电影画面。文件名中的数字为帧号。每字各取建筑原貌、变形中段和成字三帧，另有首尾全景。
- `audio/score.wav` 是沿用《江风入字》的 48 kHz 双声道合成配乐，封装时降低 1.2 dB。
- `art/建筑与字形对照图.svg` 嵌入了十六幅前后对照画面，标题和说明可编辑。文字使用思源宋体和思源黑体的 Noto CJK 版本。
- `art/credits.png` 保留上一版 1080p 结尾的演出信息，4K 版去掉角标。两版均为 22 秒，1,320 帧。
- `检查记录.txt` 列出首次起笔和开头四帧的对照结果。八格动图另外架设八台近景相机，将八段变化对齐展示。正片由一台相机连续扫过。

## 如何修改

在 `src` 内修改上表对应的模型文件。每个 `trace` 依次写出轮廓编号、起始折线、动作延迟和路径弯度。初始轮廓贴合环面、窗洞、屋脊或桥索，变形时按空间中的前后顺序错开。部分构件在转折时会短暂交叠。

`ink.svg` 是沿用的手绘字稿。修改已有点时保留各字分组、路径顺序和 M 后的坐标点写法，导出的单字 SVG 适合排版，不会反向更改动画。`vector.cjs` 读取原稿并排列八处地标，`lettering.h` 调整每个字的宽度、倾角与轮廓起点。`facade.h` 控制笔画随时间移动的顺序，`metal.h` 和 `glass.h` 控制描边、侧壁和材质。`base.h` 负责相机，`score.js` 和 `sound.js` 控制节奏和音乐。

## 本地渲染

本次使用 Linux、Bash、G++ 14.2、OpenMP、Node.js 24 和含 libx264 的 FFmpeg 7.1。解压后在工程目录中运行。脚本会覆盖同名导出文件，编辑过的导出稿可以先另存。

```bash
# 检查提前露字并导出矢量轮廓
bash check.sh

# 生成配乐并渲染 26 张 720p PPM 预览
bash run.sh check

# 完整渲染，影片与动图输出至 delivery
bash run.sh

# 另行制作对照图，需 ImageMagick、Inkscape 和 Noto CJK 字体
node src/plate.cjs delivery
```

可用 `WORKERS=3 bash run.sh` 减少并发。若只改了角标或声音，保留上次的 `cache/master4.mp4`，依次执行 `node src/music.cjs cache/score.wav` 和 `bash deliver.sh` 即可。
