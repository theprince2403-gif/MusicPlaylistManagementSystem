/*
 * MODULE 2 : PLAYBACK NAVIGATION
 */

#include <stdio.h>
#include "playback.h"
#include "../Module_1_Playlist/playlist.h"
#include "../Module_5_UserInterface/user_interface.h"

void showCurrentSong()
{
    if (isEmpty()) {
        return;
    }
    if (current == NULL) {
        printf("\nNo song is selected. Play first or last song first.\n");
        return;
    }
    printf("\n>>> Now Playing <<<");
    printHeading();
    printSong(current);
}

void playFirst()
{
    if (isEmpty()) {
        return;
    }
    current = head;
    showCurrentSong();
}

void playLast()
{
    if (isEmpty()) {
        return;
    }
    current = tail;
    showCurrentSong();
}

void playNext()
{
    if (isEmpty()) {
        return;
    }
    if (current == NULL) {
        printf("\nNo song is selected. Play first or last song first.\n");
    } else if (current->next == NULL) {
        printf("\nEnd of playlist reached. No next song.\n");
    } else {
        current = current->next;
        showCurrentSong();
    }
}

void playPrevious()
{
    if (isEmpty()) {
        return;
    }
    if (current == NULL) {
        printf("\nNo song is selected. Play first or last song first.\n");
    } else if (current->prev == NULL) {
        printf("\nBeginning of playlist reached. No previous song.\n");
    } else {
        current = current->prev;
        showCurrentSong();
    }
}
