Cyberpunk 2077 Save Backup Manager

Description
-----------
This is a Windows C application that automates backup and restoration of Cyberpunk 2077 save files. It integrates with the game execution flow to ensure save data is preserved without manual intervention.

The program dynamically locates the user save directory using the USERPROFILE environment variable. It reads a destination path from an external file (backup_folder.txt), normalizes it, and manages a dedicated backup folder.

On first execution, it creates a full backup. On subsequent runs, it restores the backup before launching the game and updates it after the game is closed.

Features
--------
- Recursive directory copy using WinAPI
- Automatic detection of save directory
- Support for local and network (UNC) paths
- Path normalization (handles "/", "\", and duplicated separators)
- Automatic restore before launch
- Automatic backup after game closes
- Overwrites existing files to keep backup in sync
- Waits for Cyberpunk2077.exe to exit before proceeding
- Basic error handling with execution halt

Workflow
--------
1. Read destination path from backup_folder.txt
2. Normalize path and append "\cyberpunk_"
3. Check if backup folder exists
   - If not: create initial backup
   - If yes: restore backup to save directory
4. Launch Cyberpunk2077.exe
5. Wait for the game process to exit
6. Copy updated saves back to backup folder

Configuration
-------------
Create a file named:

backup_folder.txt

Inside it, place the destination path. Example:

C:\Users\gabri\Documents\Saves Backups

or (network path):

\\DESKTOP-O9FNSPG\Users\Slayer\Documents\Dados (server)\0 - Users\0 - Gabriel\Savegames

Notes:
- Do NOT include "\cyberpunk_" at the end; the program adds it automatically
- Both "/" and "\" are accepted
- Duplicate slashes are normalized automatically

Build
-----
Compile using GCC (MinGW):

gcc cp2077_backup_manager.c -o backup_launcher.exe

Requirements
------------
- Windows OS
- Cyberpunk2077.exe in the same directory as the compiled executable
- Read/write permissions to the backup destination (especially for network paths)

Limitations
-----------
- Uses MAX_PATH (approx. 260 characters limit)
- Uses ANSI WinAPI (may have issues with non-ASCII characters in paths)
- Limited handling of file locks (may fail on actively used files)
- No logging system beyond console output

Behavior Notes
--------------
- If any file copy fails, execution stops immediately
- Backup is always overwritten after game closes
- Network paths depend on proper authentication and availability

Use Case
--------
Intended for users who want deterministic and automated save backup handling, especially when:
- Using multiple machines
- Storing saves on a network server
- Avoiding manual copy operations
