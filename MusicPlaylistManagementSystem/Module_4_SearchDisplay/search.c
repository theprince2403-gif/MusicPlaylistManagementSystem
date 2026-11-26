/*
 * MODULE 4 : SEARCH AND DISPLAY
 */

#include <stdio.h>
#include <string.h>
#include "search.h"
#include "../Module_1_Playlist/playlist.h"
#include "../Module_5_UserInterface/user_interface.h"

/* Exact match search (same spelling and same capital/small letters) */
void searchByTitle(char key[])
{
    struct Song *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (strcmp(temp->title, key) == 0) {
            if (found == 0) {
                printHeading();
            }
            printSong(temp);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0) {
        printf("\nNo song found with this title.\n");
    }
}

void searchByArtist(char key[])
{
    struct Song *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (strcmp(temp->artist, key) == 0) {
            if (found == 0) {
                printHeading();
            }
            printSong(temp);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0) {
        printf("\nNo song found for this artist.\n");
    }
}

/* Go from head to tail using next pointer */
void displayForward()
{
    struct Song *temp = head;

    printf("\n--- Playlist (First to Last) ---");
    printHeading();
    while (temp != NULL) {
        printSong(temp);
        temp = temp->next;
    }
}

/* Go from tail to head using prev pointer */
void displayBackward()
{
    struct Song *temp = tail;

    printf("\n--- Playlist (Last to First) ---");
    printHeading();
    while (temp != NULL) {
        printSong(temp);
        temp = temp->prev;
    }
}

void showTotalDuration()
{
    struct Song *temp = head;
    int total = 0;

    while (temp != NULL) {
        total = total + temp->duration;
        temp = temp->next;
    }
    printf("\nTotal songs    : %d\n", count);
    printf("Total duration : %d seconds (%d min %d sec)\n", total, total / 60, total % 60);
}
