/*
 * MODULE 5 : USER INTERFACE
 * Input / output helpers and all menus.
 */

#include <stdio.h>
#include <stdlib.h>
#include "user_interface.h"
#include "../Module_1_Playlist/playlist.h"
#include "../Module_2_Playback/playback.h"
#include "../Module_3_SongManagement/song_management.h"
#include "../Module_4_SearchDisplay/search.h"

/* =====================================================
   COMMON INPUT / OUTPUT FUNCTIONS
   ===================================================== */

/* Read an integer. If user types letters, ask again (no crash). */
int getInt()
{
    int x;
    int result;

    result = scanf("%d", &x);
    while (result != 1) {
        if (result == EOF) {
            exit(0);
        }
        printf("Invalid input! Please enter a number: ");
        while (getchar() != '\n') {
            /* remove wrong characters from the keyboard buffer */
        }
        result = scanf("%d", &x);
    }
    return x;
}

/* Read a text line (spaces allowed) */
void getText(char text[])
{
    if (scanf(" %49[^\n]", text) != 1) {
        exit(0);
    }
}

/* Ask title, artist and duration from the user */
void getSongDetails(char title[], char artist[], int *duration)
{
    printf("Enter song title            : ");
    getText(title);
    printf("Enter artist name           : ");
    getText(artist);
    printf("Enter duration (in seconds) : ");
    *duration = getInt();
    while (*duration <= 0) {
        printf("Duration must be more than 0. Enter again: ");
        *duration = getInt();
    }
}

void printHeading()
{
    printf("\nID    TITLE                     ARTIST               TIME\n");
    printf("-------------------------------------------------------------\n");
}

void printSong(struct Song *s)
{
    printf("%-5d %-25s %-20s %d:%02d\n", s->id, s->title, s->artist,
           s->duration / 60, s->duration % 60);
}

/* =====================================================
   MENUS
   ===================================================== */

void module1Menu()
{
    int choice;
    int position;
    int duration;
    char title[50];
    char artist[50];

    do {
        printf("\n========================================\n");
        printf("       PLAYLIST CREATION MODULE\n");
        printf("========================================\n");
        printf("1. Add song at beginning\n");
        printf("2. Add song at end\n");
        printf("3. Insert song at a position\n");
        printf("4. Back to Main Menu\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        choice = getInt();

        if (choice == 1) {
            getSongDetails(title, artist, &duration);
            addAtBeginning(title, artist, duration);
        } else if (choice == 2) {
            getSongDetails(title, artist, &duration);
            addAtEnd(title, artist, duration);
        } else if (choice == 3) {
            printf("Total songs now: %d\n", count);
            printf("Enter position (1 to %d): ", count + 1);
            position = getInt();
            if (position < 1 || position > count + 1) {
                printf("\nInvalid position! Valid range is 1 to %d.\n", count + 1);
            } else {
                getSongDetails(title, artist, &duration);
                insertAtPosition(title, artist, duration, position);
            }
        } else if (choice != 4) {
            printf("\nInvalid choice! Enter 1 to 4.\n");
        }
    } while (choice != 4);
}

void module2Menu()
{
    int choice;
    int value;
    char answer;

    do {
        printf("\n========================================\n");
        printf("    SONG DELETION AND UPDATE MODULE\n");
        printf("========================================\n");
        printf("1. Delete song by position\n");
        printf("2. Delete song by ID\n");
        printf("3. Update song title\n");
        printf("4. Update artist name\n");
        printf("5. Update song duration\n");
        printf("6. Clear complete playlist\n");
        printf("7. Back to Main Menu\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        choice = getInt();

        if (choice >= 1 && choice <= 6 && isEmpty()) {
            continue;                   /* empty playlist: show message only */
        }

        if (choice == 1) {
            printf("Enter position to delete: ");
            value = getInt();
            deleteByPosition(value);
        } else if (choice == 2) {
            printf("Enter song ID to delete: ");
            value = getInt();
            deleteById(value);
        } else if (choice == 3) {
            printf("Enter song ID to update: ");
            value = getInt();
            updateTitle(value);
        } else if (choice == 4) {
            printf("Enter song ID to update: ");
            value = getInt();
            updateArtist(value);
        } else if (choice == 5) {
            printf("Enter song ID to update: ");
            value = getInt();
            updateDuration(value);
        } else if (choice == 6) {
            printf("Clear all songs? (y/n): ");
            scanf(" %c", &answer);
            if (answer == 'y' || answer == 'Y') {
                clearPlaylist();
                printf("\nPlaylist cleared.\n");
            } else {
                printf("\nCancelled.\n");
            }
        } else if (choice != 7) {
            printf("\nInvalid choice! Enter 1 to 7.\n");
        }
    } while (choice != 7);
}

void module3Menu()
{
    int choice;

    do {
        printf("\n========================================\n");
        printf("      PLAYBACK NAVIGATION MODULE\n");
        printf("========================================\n");
        printf("1. Play first song\n");
        printf("2. Play last song\n");
        printf("3. Play next song\n");
        printf("4. Play previous song\n");
        printf("5. Display current song\n");
        printf("6. Back to Main Menu\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        choice = getInt();

        if (choice == 1) {
            playFirst();
        } else if (choice == 2) {
            playLast();
        } else if (choice == 3) {
            playNext();
        } else if (choice == 4) {
            playPrevious();
        } else if (choice == 5) {
            showCurrentSong();
        } else if (choice != 6) {
            printf("\nInvalid choice! Enter 1 to 6.\n");
        }
    } while (choice != 6);
}

void module4Menu()
{
    int choice;
    char key[50];

    do {
        printf("\n========================================\n");
        printf("       SEARCH AND DISPLAY MODULE\n");
        printf("========================================\n");
        printf("1. Search song by title\n");
        printf("2. Search song by artist\n");
        printf("3. Display all songs (forward)\n");
        printf("4. Display all songs (backward)\n");
        printf("5. Show total playlist duration\n");
        printf("6. Back to Main Menu\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        choice = getInt();

        if (choice >= 1 && choice <= 5 && isEmpty()) {
            continue;                   /* empty playlist: show message only */
        }

        if (choice == 1) {
            printf("Enter title to search: ");
            getText(key);
            searchByTitle(key);
        } else if (choice == 2) {
            printf("Enter artist to search: ");
            getText(key);
            searchByArtist(key);
        } else if (choice == 3) {
            displayForward();
        } else if (choice == 4) {
            displayBackward();
        } else if (choice == 5) {
            showTotalDuration();
        } else if (choice != 6) {
            printf("\nInvalid choice! Enter 1 to 6.\n");
        }
    } while (choice != 6);
}

void mainMenu()
{
    int choice;

    do {
        printf("\n========================================\n");
        printf("       MUSIC PLAYLIST MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Playlist Creation Module\n");
        printf("2. Song Deletion and Update Module\n");
        printf("3. Playback Navigation Module\n");
        printf("4. Search and Display Module\n");
        printf("5. Exit\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        choice = getInt();

        if (choice == 1) {
            module1Menu();
        } else if (choice == 2) {
            module2Menu();
        } else if (choice == 3) {
            module3Menu();
        } else if (choice == 4) {
            module4Menu();
        } else if (choice == 5) {
            clearPlaylist();            /* free all memory before exit */
            printf("\nMemory freed. Thank you. Goodbye!\n");
        } else {
            printf("\nInvalid choice! Enter 1 to 5.\n");
        }
    } while (choice != 5);
}
