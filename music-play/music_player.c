// 简易音乐播放器：用控制台输出模拟播放。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 50
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front, *rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

void showSong(Song song) {
    printf("《%s》 | %s | %s\n", song.name, song.artist, song.album);
}

ListNode *createListNode(Song song) {
    ListNode *node = malloc(sizeof *node);
    if (node) {
        node->song = song;
        node->next = NULL;
    }
    return node;
}

void addSong(ListNode **head, Song song) {
    ListNode *node = createListNode(song);
    if (!node) {
        puts("内存分配失败");
        return;
    }
    while (*head) head = &(*head)->next;
    *head = node;
    puts("歌曲已添加");
}

ListNode *findSong(ListNode *head, const char *name) {
    while (head && strcmp(head->song.name, name) != 0)
        head = head->next;
    return head;
}

void deleteSong(ListNode **head, const char *name) {
    // 定位指向目标节点的指针，删除首节点也适用。
    while (*head && strcmp((*head)->song.name, name) != 0)
        head = &(*head)->next;
    if (!*head) {
        puts("未找到歌曲");
        return;
    }
    ListNode *old = *head;
    *head = old->next;
    free(old);
    puts("已删除歌曲");
}

int getListLength(ListNode *head) {
    int n = 0;
    for (; head; head = head->next) ++n;
    return n;
}

void displayAllSongs(ListNode *head) {
    printf("歌曲列表（共 %d 首）\n", getListLength(head));
    for (int i = 1; head; ++i, head = head->next) {
        printf("%d. ", i);
        showSong(head->song);
    }
}

void sortSongs(ListNode *head) {
    // 冒泡排序，交换整条歌曲信息，保持歌名与歌手、专辑对应。
    for (ListNode *end = NULL; head != end; ) {
        ListNode *p = head;
        while (p->next != end) {
            if (strcmp(p->song.name, p->next->song.name) > 0) {
                Song tmp = p->song;
                p->song = p->next->song;
                p->next->song = tmp;
            }
            p = p->next;
        }
        end = p;
    }
}

void initQueue(Queue *q) {
    q->front = q->rear = NULL;
    q->size = 0;
}

void enqueue(Queue *q, Song song) {
    QueueNode *node = malloc(sizeof *node);
    if (!node) {
        puts("内存分配失败");
        return;
    }
    node->song = song;
    node->next = NULL;
    if (q->rear) q->rear->next = node;
    else q->front = node;
    q->rear = node;
    ++q->size;
    puts("已加入播放队列");
}

int dequeue(Queue *q, Song *out) {
    if (!q->front) return 0;
    QueueNode *node = q->front;
    *out = node->song;
    q->front = node->next;
    if (!q->front) q->rear = NULL;
    --q->size;
    free(node);
    return 1;
}

void displayQueue(Queue *q) {
    printf("播放队列（共 %d 首）\n", q->size);
    for (QueueNode *p = q->front; p; p = p->next)
        showSong(p->song);
}

void clearQueue(Queue *q) {
    Song tmp;
    while (dequeue(q, &tmp)) {}
}

// Fisher-Yates 洗牌后写回原节点，不改变队列长度和首尾指针。
void shuffleQueue(Queue *q) {
    if (q->size < 2) {
        puts("不足两首，无需打乱");
        return;
    }
    Song *songs = malloc((size_t)q->size * sizeof *songs);
    if (!songs) {
        puts("内存分配失败");
        return;
    }
    int i = 0;
    for (QueueNode *p = q->front; p; p = p->next)
        songs[i++] = p->song;
    for (i = q->size - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        Song tmp = songs[i];
        songs[i] = songs[j];
        songs[j] = tmp;
    }
    i = 0;
    for (QueueNode *p = q->front; p; p = p->next)
        p->song = songs[i++];
    free(songs);
    puts("播放队列已打乱");
}

void initStack(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

int push(Stack *s, Song song) {
    StackNode *node = malloc(sizeof *node);
    if (!node) return 0;
    node->song = song;
    node->next = s->top;
    s->top = node;
    ++s->size;
    return 1;
}

int pop(Stack *s, Song *out) {
    if (!s->top) return 0;
    StackNode *node = s->top;
    *out = node->song;
    s->top = node->next;
    free(node);
    --s->size;
    return 1;
}

void displayStack(Stack *s) {
    printf("播放历史（共 %d 首，最近播放在前）\n", s->size);
    for (StackNode *p = s->top; p; p = p->next)
        showSong(p->song);
}

void clearStack(Stack *s) {
    Song tmp;
    while (pop(s, &tmp)) {}
}

ListNode *getRandomSong(ListNode *head) {
    int n = getListLength(head);
    if (!n) return NULL;
    int index = rand() % n;
    while (index-- > 0) head = head->next;
    return head;
}

// 统一按行读取，超长时丢弃本行余下内容，避免影响下一项。
int readLine(const char *prompt, char *buf, int capacity) {
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(buf, capacity, stdin)) return 0;
        size_t len = strcspn(buf, "\r\n");
        if (!buf[len]) {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                while (c != '\n' && c != EOF) c = getchar();
                printf("输入过长，最多 %d 字节\n", capacity - 1);
                continue;
            }
        }
        buf[len] = '\0';
        if (buf[strspn(buf, " \t")]) return 1;
        puts("输入不能为空");
    }
}

int inputSong(Song *song) {
    return readLine("歌曲名称：", song->name, MAX_NAME_LEN)
        && readLine("歌手：", song->artist, MAX_ARTIST_LEN)
        && readLine("专辑：", song->album, MAX_ALBUM_LEN);
}

void modifySong(ListNode *node) {
    Song song;
    puts("请输入新的歌曲信息");
    if (inputSong(&song)) {
        node->song = song;
        puts("歌曲已修改");
    }
}

int choice(void) {
    char line[32];
    if (!readLine("请选择操作：", line, sizeof line)) return 0;
    if (line[0] >= '0' && line[0] <= '9' && !line[1])
        return line[0] - '0';
    return -1;
}

void showSongMenu(ListNode **head) {
    char name[MAX_NAME_LEN];
    Song song;
    for (;;) {
        puts("\n歌曲管理\n1.添加歌曲  2.删除歌曲  3.修改歌曲  4.查询歌曲"
             "\n5.显示所有歌曲  6.按名称排序  0.返回");
        int op = choice();
        switch (op) {
            case 0: return;
            case 1:
                if (inputSong(&song)) addSong(head, song);
                break;
            case 2:
            case 3:
            case 4: {
                if (!readLine("待操作的歌名：", name, sizeof name)) return;
                ListNode *p = findSong(*head, name);
                if (!p) puts("未找到歌曲");
                else if (op == 2) deleteSong(head, name);
                else if (op == 3) modifySong(p);
                else showSong(p->song);
                break;
            }
            case 5: displayAllSongs(*head); break;
            case 6: sortSongs(*head); displayAllSongs(*head); break;
            default: puts("无效选项");
        }
    }
}

void showQueueMenu(ListNode *head, Queue *q) {
    char name[MAX_NAME_LEN];
    for (;;) {
        puts("\n播放队列管理\n1.添加歌曲到队列  2.显示队列  3.清空队列  4.随机打乱队列  0.返回");
        switch (choice()) {
            case 0: return;
            case 1: {
                if (!readLine("请输入歌名：", name, sizeof name)) return;
                ListNode *p = findSong(head, name);
                if (p) enqueue(q, p->song);
                else puts("未找到歌曲");
                break;
            }
            case 2: displayQueue(q); break;
            case 3: clearQueue(q); puts("播放队列已清空"); break;
            case 4: shuffleQueue(q); break;
            default: puts("无效选项");
        }
    }
}

void showMainMenu(void) {
    puts("\n========== 音乐播放器 ==========\n1.歌曲管理  2.播放队列管理  3.播放历史查看"
         "\n4.播放队首歌曲  5.从歌曲列表随机播放  0.退出程序");
}

int main(void) {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    ListNode *head = NULL;
    Queue queue;
    Stack history;
    initQueue(&queue);
    initStack(&history);
    srand((unsigned)time(NULL));
    for (;;) {
        showMainMenu();
        int op = choice();
        if (!op) break;
        switch (op) {
            case 1: showSongMenu(&head); break;
            case 2: showQueueMenu(head, &queue); break;
            case 3: displayStack(&history); break;
            case 4:
            case 5: {
                Song song;
                if (op == 4) {
                    if (!dequeue(&queue, &song)) {
                        puts("播放队列为空");
                        break;
                    }
                } else {
                    ListNode *p = getRandomSong(head);
                    if (!p) {
                        puts("歌曲列表为空");
                        break;
                    }
                    song = p->song;
                }
                printf("正在播放：");
                showSong(song);
                if (!push(&history, song)) puts("内存不足，无法保存播放历史");
                break;
            }
            default: puts("无效选项");
        }
    }
    while (head) {
        ListNode *next = head->next;
        free(head);
        head = next;
    }
    clearQueue(&queue);
    clearStack(&history);
    return 0;
}
