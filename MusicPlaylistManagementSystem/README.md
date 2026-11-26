# Music Playlist Management System

College DSA lab project in **C** using a **Doubly Linked List**.
Console based. Music playback is only simulated on the screen.

## Files

```
MusicPlaylistManagementSystem/
    main.c
    Module_1_Playlist/
        playlist.c          playlist.h
    Module_2_Playback/
        playback.c          playback.h
    Module_3_SongManagement/
        song_management.c   song_management.h
    Module_4_SearchDisplay/
        search.c            search.h
    Module_5_UserInterface/
        user_interface.c    user_interface.h
    README.md
```

## Modules

1. Playlist (`Module_1_Playlist`): Song structure, global list pointers, node creation, add at beginning, add at end, insert at position, `isEmpty`, `findById`
2. Playback (`Module_2_Playback`): first, last, next, previous, current song
3. Song Management (`Module_3_SongManagement`): delete by position or ID, update title / artist / duration, clear playlist
4. Search and Display (`Module_4_SearchDisplay`): search by title or artist, forward display, backward display, total duration
5. User Interface (`Module_5_UserInterface`): input helpers (`getInt`, `getText`, `getSongDetails`), print helpers, all menus and the main menu loop

## Compile and Run

```
gcc main.c Module_1_Playlist/playlist.c Module_2_Playback/playback.c Module_3_SongManagement/song_management.c Module_4_SearchDisplay/search.c Module_5_UserInterface/user_interface.c -o playlist
```

Windows: `playlist.exe`

Linux / macOS: `./playlist`

## Notes

- Positions start from 1.
- Duration is entered in seconds (3 min 35 sec = 215).
- Search needs the exact same spelling and same capital/small letters.
- Memory is freed on delete, on clear and on exit.
