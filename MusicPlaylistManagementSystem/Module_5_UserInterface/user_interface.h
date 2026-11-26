#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "../Module_1_Playlist/playlist.h"

/* Input helpers */
int getInt(void);
void getText(char text[]);
void getSongDetails(char title[], char artist[], int *duration);

/* Output helpers */
void printHeading(void);
void printSong(struct Song *s);

/* Menus */
void module1Menu(void);         /* Playlist Creation menu */
void module2Menu(void);         /* Song Deletion and Update menu */
void module3Menu(void);         /* Playback Navigation menu */
void module4Menu(void);         /* Search and Display menu */
void mainMenu(void);            /* Main menu loop */

#endif
