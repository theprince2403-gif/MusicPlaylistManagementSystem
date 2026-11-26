#ifndef PLAYLIST_H
#define PLAYLIST_H

/* ---------- Song node ---------- */
struct Song {
    int id;
    char title[50];
    char artist[50];
    int duration;               /* in seconds */
    struct Song *prev;          /* address of previous song */
    struct Song *next;          /* address of next song */
};

/* ---------- Global pointers and counters (defined in playlist.c) ---------- */
extern struct Song *head;       /* first song */
extern struct Song *tail;       /* last song */
extern struct Song *current;    /* selected song for playback */
extern int nextId;              /* automatic ID for the next song */
extern int count;               /* total songs in the playlist */

/* Core list helpers */
struct Song *createNode(char title[], char artist[], int duration);
int isEmpty(void);
struct Song *findById(int id);

/* Playlist creation */
void addAtBeginning(char title[], char artist[], int duration);
void addAtEnd(char title[], char artist[], int duration);
void insertAtPosition(char title[], char artist[], int duration, int position);

#endif
