#ifndef SONG_MANAGEMENT_H
#define SONG_MANAGEMENT_H

#include "../Module_1_Playlist/playlist.h"

void deleteNode(struct Song *node);
void deleteByPosition(int position);
void deleteById(int id);
void updateTitle(int id);
void updateArtist(int id);
void updateDuration(int id);
void clearPlaylist(void);

#endif
