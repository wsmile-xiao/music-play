#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 64
#define ARTIST_LEN 64

typedef struct Song { int id; char title[NAME_LEN]; char artist[ARTIST_LEN]; struct Song *next; } Song;
typedef struct QueueNode { Song *song; struct QueueNode *next; } QueueNode;
typedef struct { QueueNode *front, *rear; } PlayQueue;
typedef struct HistoryNode { Song *song; struct HistoryNode *next; } HistoryNode;

static void trim_newline(char *s) { s[strcspn(s, "\n")] = '\0'; }
static void read_line(const char *prompt, char *buf, size_t size) { printf("%s", prompt); if (fgets(buf, (int)size, stdin)) trim_newline(buf); else buf[0] = '\0'; }
static int read_int(const char *prompt) { char b[32]; read_line(prompt, b, sizeof b); return (int)strtol(b, NULL, 10); }

static Song *find_song(Song *head, int id) { for (; head; head = head->next) if (head->id == id) return head; return NULL; }
static int next_id(Song *head) { int max = 0; for (; head; head = head->next) if (head->id > max) max = head->id; return max + 1; }
static void list_songs(Song *head) { if (!head) { puts("暂无歌曲。"); return; } puts("\nID   歌名                         歌手"); puts("---------------------------------------------"); for (; head; head = head->next) printf("%-4d %-28s %s\n", head->id, head->title, head->artist); }
static void add_song(Song **head) { Song *n = calloc(1, sizeof *n); if (!n) { puts("内存分配失败。"); return; } n->id = next_id(*head); read_line("歌名: ", n->title, sizeof n->title); read_line("歌手: ", n->artist, sizeof n->artist); if (!n->title[0]) { free(n); puts("歌名不能为空。"); return; } if (!*head) *head = n; else { Song *p = *head; while (p->next) p = p->next; p->next = n; } printf("已添加，歌曲 ID=%d\n", n->id); }
static void delete_song(Song **head) { int id = read_int("要删除的歌曲 ID: "); Song *p = NULL, *cur = *head; while (cur && cur->id != id) { p = cur; cur = cur->next; } if (!cur) { puts("未找到歌曲。"); return; } if (p) p->next = cur->next; else *head = cur->next; free(cur); puts("已删除。"); }

static void enqueue(PlayQueue *q, Song *s) { QueueNode *n = malloc(sizeof *n); if (!n) return; n->song = s; n->next = NULL; if (q->rear) q->rear->next = n; else q->front = n; q->rear = n; }
static Song *dequeue(PlayQueue *q) { if (!q->front) return NULL; QueueNode *n = q->front; Song *s = n->song; q->front = n->next; if (!q->front) q->rear = NULL; free(n); return s; }
static void show_queue(const PlayQueue *q) { if (!q->front) { puts("播放队列为空。"); return; } puts("播放队列:"); for (QueueNode *n = q->front; n; n = n->next) printf("  [%d] %s - %s\n", n->song->id, n->song->title, n->song->artist); }
static void push_history(HistoryNode **top, Song *s) { HistoryNode *n = malloc(sizeof *n); if (!n) return; n->song = s; n->next = *top; *top = n; }
static void show_history(const HistoryNode *top) { if (!top) { puts("暂无播放历史。"); return; } puts("播放历史（最近播放在前）:"); for (; top; top = top->next) printf("  [%d] %s - %s\n", top->song->id, top->song->title, top->song->artist); }

static void menu(void) { puts("\n====== 音乐播放器 ======"); puts("1. 添加歌曲   2. 删除歌曲   3. 歌曲列表"); puts("4. 加入播放队列  5. 播放下一首  6. 查看播放队列"); puts("7. 查看播放历史  0. 退出"); }
int main(void) {
    Song *library = NULL; PlayQueue queue = {0}; HistoryNode *history = NULL;
    for (;;) { menu(); int choice = read_int("请选择: ");
        if (choice == 0) break;
        if (choice == 1) add_song(&library);
        else if (choice == 2) delete_song(&library);
        else if (choice == 3) list_songs(library);
        else if (choice == 4) { int id = read_int("歌曲 ID: "); Song *s = find_song(library, id); if (s) { enqueue(&queue, s); puts("已加入播放队列。"); } else puts("未找到歌曲。"); }
        else if (choice == 5) { Song *s = dequeue(&queue); if (s) { printf("正在播放: %s - %s\n", s->title, s->artist); push_history(&history, s); } else puts("播放队列为空。"); }
        else if (choice == 6) show_queue(&queue);
        else if (choice == 7) show_history(history);
        else puts("无效选项。");
    }
    while (queue.front) dequeue(&queue); while (history) { HistoryNode *n = history->next; free(history); history = n; } while (library) { Song *n = library->next; free(library); library = n; }
    puts("感谢使用音乐播放器！"); return 0;
}
