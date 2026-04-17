#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int copyFile(const char *src, const char *dst) {
    if (!CopyFile(src, dst, FALSE)) {
        printf("Error copying File: %s\n", src);
        system("PAUSE");
        return 0;
    }
    else
    {
        return 1;
    }
    
}

void createDirectories(const char *path) {
    char temp[MAX_PATH];
    snprintf(temp, MAX_PATH, "%s", path);

    char *p = temp;

    // trata prefixo UNC: \\servidor\share
    if (strncmp(temp, "\\\\", 2) == 0) {
        p = strchr(temp + 2, '\\'); // fim do servidor
        if (p) p = strchr(p + 1, '\\'); // fim do share
        if (!p) return;
    }

    for (; *p; p++) {
        if (*p == '\\') {
            *p = '\0';
            CreateDirectory(temp, NULL);
            *p = '\\';
        }
    }

    CreateDirectory(temp, NULL);
}

int copyDirectory(const char *src, const char *dst) {
    WIN32_FIND_DATA findData;
    char searchPath[MAX_PATH];

    snprintf(searchPath, MAX_PATH, "%s\\*", src);

    HANDLE hFind = FindFirstFile(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        printf("Error opening directory: %s\n", src);
        system("PAUSE");
        return 0;
    }

    createDirectories(dst);

    do {
        if (strcmp(findData.cFileName, ".") == 0 ||
            strcmp(findData.cFileName, "..") == 0) {
            continue;
        }

        char srcPath[MAX_PATH];
        char dstPath[MAX_PATH];

        snprintf(srcPath, MAX_PATH, "%s\\%s", src, findData.cFileName);
        snprintf(dstPath, MAX_PATH, "%s\\%s", dst, findData.cFileName);

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) 
        {
            if (!copyDirectory(srcPath, dstPath)) 
            {
                FindClose(hFind);
                return 0;
            }
        } 
        else 
        {
            if (!copyFile(srcPath, dstPath)) 
            {
                FindClose(hFind);
                return 0;
            }
        }

    } 
    while (FindNextFile(hFind, &findData) != 0);

    FindClose(hFind);

    return 1;
}

void getExecutableDirectory(char *buffer) {
    GetModuleFileName(NULL, buffer, MAX_PATH);

    char *lastSlash = strrchr(buffer, '\\');
    if (lastSlash) {
        *lastSlash = '\0';
    }
}

int launchGame() {
    char exeDir[MAX_PATH];
    char gamePath[MAX_PATH];

    getExecutableDirectory(exeDir);

    snprintf(gamePath, MAX_PATH, "%s\\Cyberpunk2077.exe", exeDir);

    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi = {0};

    si.cb = sizeof(si);

    if (!CreateProcess(
            gamePath,
            NULL,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            exeDir,
            &si,
            &pi)) {

        printf("Erro launching the game.\n");
        system("PAUSE");
        return 0;
    }

    printf("Game Launched sucessfully\n");

    // Espera o jogo fechar
    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("Game closed\n");

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 1;
}

int main() {
    char origem[MAX_PATH];
    char destino[MAX_PATH]; 

    char *userProfile = getenv("USERPROFILE");

    if (userProfile == NULL) {
        printf("Error retrieving USERPROFILE\n");
        system("PAUSE");
        return 1;
    }

    snprintf(
        origem,
        MAX_PATH,
        "%s\\Saved Games\\CD Projekt Red\\Cyberpunk 2077",
        userProfile
    );

    FILE *file = fopen("backup_folder.txt", "r");

    if (file == NULL) {
        printf("Error opening backup_folder.txt\n");
        system("PAUSE");
        return 1;
    }

    if (fgets(destino, MAX_PATH, file) == NULL) {
        printf("Error reading destination path\n");
        fclose(file);
        system("PAUSE");
        return 1;
    }

    fclose(file);

   destino[strcspn(destino, "\r\n")] = 0;

    // normaliza barras: troca '/' por '\'
    for (int i = 0; destino[i]; i++) {
        if (destino[i] == '/') {
            destino[i] = '\\';
        }
    }

    char normalizado[MAX_PATH];
    int j = 0;

    for (int i = 0; destino[i] && j < MAX_PATH - 1; i++) {
        if (destino[i] == '\\' && destino[i + 1] == '\\') {
            // mantém apenas se for início UNC (\\servidor)
            if (i == 0) {
                normalizado[j++] = '\\';
                normalizado[j++] = '\\';
                i++; // pula próximo
            }
            // caso contrário, ignora duplicata
        } else {
            normalizado[j++] = destino[i];
        }
    }
    normalizado[j] = '\0';

    strcpy(destino, normalizado);

    // adiciona pasta final com segurança
    if (strlen(destino) + strlen("\\cyberpunk_") < MAX_PATH) {
        strcat(destino, "\\cyberpunk_");
    } else {
        printf("Path too long\n");
        system("PAUSE");
        return 1;
    }

    //logica de backup

    DWORD attr = GetFileAttributes(destino);

    if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY)) 
    {
        //→ backup inicial
        printf("Initial backup...\n");
        if (!copyDirectory(origem, destino)) 
        {
            return 1;
        }
        printf("Initial backup completed\n");
        
    }
    else
    {
        if (!copyDirectory(destino, origem)) 
        {
            return 1;
        }
        printf("Restore completed successfully\n");
    }

    if (!launchGame()) 
    {
        return 1;
    }

    if (!copyDirectory(origem, destino)) 
    {
        return 1;
    }

    printf("Backup completed successfully\n");

    return 0;
}