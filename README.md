# C 版本音乐播放器

`music_player.c` 是一个命令行音乐播放器示例，按课程要求使用三种数据结构：

- 链表：维护歌曲库，支持添加、删除和遍历。
- 队列：维护待播放歌曲，先进先出播放。
- 栈：维护播放历史，最近播放的歌曲在最前面。

## 编译运行

在 VS Code 的终端中进入本目录后执行：

```bash
gcc -std=c11 -Wall -Wextra -o music_player music_player.c
./music_player
```

Windows MinGW 可运行 `music_player.exe`。
