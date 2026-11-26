/*
 * MODULE 1 : PLAYLIST CREATION
 * Song data structure, global list pointers, node creation and insertion.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "playlist.h"

/* ---------- Global pointers and counters ---------- */
struct Song *head = NULL;       /* first song */
struct Song *tail = NULL;       /* last song */
struct Song *current = NULL;    /* selected song for playback */
int nextId = 1;                 /* automatic ID for the next song */
int count = 0;                  /* total songs in the playlist */

/* Create a new node using malloc */
struct Song *createNode(char title[], char artist[], int duration)
{
    struct Song *newNode;

    newNode = (struct Song *)malloc(sizeof(struct Song));
    if (newNode == NULL) {
        printf("Memory not available!\n");
        return NULL;
    }
    newNode->id = nextId;
    nextId++;
    strcpy(newNode->title, title);
    strcpy(newNode->artist, artist);
    newNode->duration = duration;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

/* Returns 1 if playlist is empty */
int isEmpty()
{
    if (head == NULL) {
        printf("\nPlaylist is empty. Please add songs first.\n");
        return 1;
    }
    return 0;
}

/* Search a song by ID, returns NULL if not found */
struct Song *findById(int id)
{
    struct Song *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void addAtBeginning(char title[], char artist[], int duration)
{
    struct Song *newNode = createNode(title, artist, duration);

    if (newNode == NULL) {
        return;
    }
    if (head == NULL) {             /* list is empty */
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;       /* new node points to old first node */
        head->prev = newNode;       /* old first node points back to new node */
        head = newNode;             /* head moves to new node */
    }
    count++;
    printf("\nSong added at the beginning (ID = %d).\n", newNode->id);
}

void addAtEnd(char title[], char artist[], int duration)
{
    struct Song *newNode = createNode(title, artist, duration);

    if (newNode == NULL) {
        return;
    }
    if (head == NULL) {             /* list is empty */
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;       /* old last node points to new node */
        newNode->prev = tail;       /* new node points back to old last node */
        tail = newNode;             /* tail moves to new node */
    }
    count++;
    printf("\nSong added at the end (ID = %d).\n", newNode->id);
}

void insertAtPosition(char title[], char artist[], int duration, int position)
{
    struct Song *newNode;
    struct Song *temp;
    int i;

    if (position == 1) {
        addAtBeginning(title, artist, duration);
        return;
    }
    if (position == count + 1) {
        addAtEnd(title, artist, duration);
        return;
    }

    /* middle position: go to the node just before the position */
    newNode = createNode(title, artist, duration);
    if (newNode == NULL) {
        return;
    }
    temp = head;
    for (i = 1; i < position - 1; i++) {
        temp = temp->next;
    }

    newNode->next = temp->next;     /* 1. new node -> next node */
    newNode->prev = temp;           /* 2. new node <- previous node */
    temp->next->prev = newNode;     /* 3. next node <- new node */
    temp->next = newNode;           /* 4. previous node -> new node */

    count++;
    printf("\nSong inserted at position %d (ID = %d).\n", position, newNode->id);
}
