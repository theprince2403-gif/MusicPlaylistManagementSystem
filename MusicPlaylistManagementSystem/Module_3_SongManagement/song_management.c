/*
 * MODULE 3 : SONG DELETION AND UPDATE
 */

#include <stdio.h>
#include <stdlib.h>
#include "song_management.h"
#include "../Module_5_UserInterface/user_interface.h"

/* Delete one node (first, last or middle) and free its memory */
void deleteNode(struct Song *node)
{
    if (node->prev == NULL) {           /* deleting first node */
        head = node->next;
    } else {
        node->prev->next = node->next;
    }

    if (node->next == NULL) {           /* deleting last node */
        tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }

    if (current == node) {              /* deleted song was selected */
        current = NULL;
    }

    free(node);
    count--;
}

void deleteByPosition(int position)
{
    struct Song *temp = head;
    int i;

    if (position < 1 || position > count) {
        printf("\nInvalid position! Valid range is 1 to %d.\n", count);
        return;
    }
    for (i = 1; i < position; i++) {
        temp = temp->next;
    }
    printf("\nDeleted song: %s\n", temp->title);
    deleteNode(temp);
}

void deleteById(int id)
{
    struct Song *temp = findById(id);

    if (temp == NULL) {
        printf("\nSong with ID %d not found.\n", id);
        return;
    }
    printf("\nDeleted song: %s\n", temp->title);
    deleteNode(temp);
}

void updateTitle(int id)
{
    struct Song *temp = findById(id);

    if (temp == NULL) {
        printf("\nSong with ID %d not found.\n", id);
        return;
    }
    printf("Enter new title: ");
    getText(temp->title);
    printf("\nTitle updated.\n");
}

void updateArtist(int id)
{
    struct Song *temp = findById(id);

    if (temp == NULL) {
        printf("\nSong with ID %d not found.\n", id);
        return;
    }
    printf("Enter new artist name: ");
    getText(temp->artist);
    printf("\nArtist updated.\n");
}

void updateDuration(int id)
{
    struct Song *temp = findById(id);
    int newDuration;

    if (temp == NULL) {
        printf("\nSong with ID %d not found.\n", id);
        return;
    }
    printf("Enter new duration (in seconds): ");
    newDuration = getInt();
    if (newDuration <= 0) {
        printf("\nDuration must be more than 0.\n");
        return;
    }
    temp->duration = newDuration;
    printf("\nDuration updated.\n");
}

/* Delete all nodes one by one */
void clearPlaylist()
{
    struct Song *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    tail = NULL;
    current = NULL;
    count = 0;
}
