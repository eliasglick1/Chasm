#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#define EXP_BUF_SIZE_INCREASE 20
#define CMD_BUF_SIZE_INCREASE 41
#define MAX_ERROR_CODE_STR_LENGTH 12

int openFile(char* filename, char** returnBuf, size_t* returnSize) {
    if (!returnBuf) return 1;

    FILE* fp = fopen(filename, "rb");
    if (!fp) return 1;

    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return 1; }
    long fsize = ftell(fp);
    if (fsize == -1L) { fclose(fp); return 1; }
    rewind(fp);

    *returnBuf = malloc((size_t)fsize + 1);
    if (!*returnBuf) { fclose(fp); return 1; }
    size_t bytesRead = fread(*returnBuf, 1, (size_t)fsize, fp);
    fclose(fp);
    if (bytesRead != (size_t)fsize) { free(*returnBuf); *returnBuf = NULL; return 1; }

    (*returnBuf)[fsize] = '\0';
    *returnSize = (size_t)fsize;

    return 0;
}

size_t normalizeLineEndings(char* file, size_t fsize) {
    size_t write = 0;
    for (size_t read = 0; read < fsize; read++) {
        if (file[read] == '\r' && file[read + 1] == '\n') {
            continue;
        } else {
            file[write] = file[read];
            write++;
        }
    }

    file[write] = '\0';

    return write;
}

void printFail(size_t* failCount, const char* file, const char* reason) {
    printf("\033[1;31m%s : FAILURE (%s)\033[0m\n", file, reason);
    (*failCount)++;
    return;
}

// return 1s are temporary
int main(int argc, char* argv[]) {
    if (argc < 3) {
        // Usage
        printf("`test-tokens` requires at least one file.\n");
        return 1;
    }

    size_t failCount = 0;
    size_t fileCount = argc - 2;

    for (int i = 2; i < argc; i++) {
        // ENOENT = missing file, if the file is missing, don't print the message
        if (remove("out.out") != 0 && errno != ENOENT) printf("`out.out` could not be deleted.\n");
        if (remove("err.out") != 0 && errno != ENOENT) printf("`err.out` could not be deleted.\n");

        char* s = argv[i];
        size_t expBufSize = strlen(s) + EXP_BUF_SIZE_INCREASE;
        size_t cmdBufSize = strlen(s) + CMD_BUF_SIZE_INCREASE;

        char expBuf[expBufSize];
        char cmdBuf[cmdBufSize];
        
        // Get last slash & dot position
        char* slashPtr = strrchr(s, '/');
        char* dotPtr = strrchr(s, '.');
        if (dotPtr == NULL || slashPtr == NULL) {
            printFail(&failCount, s, "file path invalid");
            continue;
        }
        if (dotPtr <= slashPtr) {
            printFail(&failCount, s, "file path invalid");
            continue;
        }

        size_t expPath = snprintf(expBuf, expBufSize, "%.*s/exp-t/%.*s.tokens.expected", (int)(slashPtr - s), s, (int)(dotPtr - (slashPtr + 1)), slashPtr + 1);
        if (expPath >= expBufSize) {
            printFail(&failCount, s, "path too long");
            continue;
        }

        size_t cmdS = snprintf(cmdBuf, cmdBufSize, "%s --tokens %s > out.out 2> err.out", argv[1], s);
        if (cmdS >= cmdBufSize) {
            printFail(&failCount, s, "command too long");
            continue;
        }

        // expBuf - expected output path
        // s - .cm path
        int out = system(cmdBuf);

        if (out == -1) {
            printFail(&failCount, s, "command execution failed");
            continue;
        }

        char *outOut = NULL, *errOut = NULL, *expTxt = NULL;
        size_t outSz, errSz, expSz;

        int outTxtRes = openFile("out.out", &outOut, &outSz);
        int errTxtRes = openFile("err.out", &errOut, &errSz);
        int expTxtRes = openFile(expBuf, &expTxt, &expSz);

        if (outTxtRes == 1 || errTxtRes == 1 || expTxtRes == 1) {
            free(outOut);
            free(errOut);
            free(expTxt);
            if (outTxtRes == 1) printFail(&failCount, s, "failed to read stdout");
            else if (errTxtRes == 1) printFail(&failCount, s, "failed to read stderr");
            else if (expTxtRes == 1) printFail(&failCount, s, "failed to read expected output");
            else printFail(&failCount, s, "an unknown read error occurred");
            continue;
        }

        // Normalize line endings
        outSz = normalizeLineEndings(outOut, outSz);
        errSz = normalizeLineEndings(errOut, errSz);
        expSz = normalizeLineEndings(expTxt, expSz);

        // Get length of the final file
        char exitCodeStr[MAX_ERROR_CODE_STR_LENGTH]; // 32-bit int + null terminator
        snprintf(exitCodeStr, MAX_ERROR_CODE_STR_LENGTH, "%d", out);
        size_t outputFileLen = \
            strlen("[stdout]\n") + \
            strlen("[stderr]\n") + \
            strlen("[exitcode]\n") + \
            outSz + errSz + \
            strlen(exitCodeStr) + \
            strlen("\n") + \
            1; // \0
        
        char* outputFileStr = malloc(outputFileLen);
        if (!outputFileStr) {
            free(outOut);
            free(errOut);
            free(expTxt);
            printFail(&failCount, s, "memory allocation failed");
            continue;
        }

        size_t outputFileRes = snprintf(
            outputFileStr,
            outputFileLen,
            "[stdout]\n%s[stderr]\n%s[exitcode]\n%d\n",
            outOut,
            errOut,
            out
        );
        if (outputFileRes >= outputFileLen) {
            free(outputFileStr);
            free(outOut);
            free(errOut);
            free(expTxt);
            printFail(&failCount, s, "failed to build output text");
            continue;
        }

        // Check if the expected and results are equal
        if (outputFileLen - 1 != expSz) printFail(&failCount, s, "output did not match");
        else if (memcmp(expTxt, outputFileStr, expSz) != 0) printFail(&failCount, s, "output did not match");
        else printf("\033[32m%s : SUCCESS\033[0m\n", s);
        
        free(outputFileStr);
        free(outOut);
        free(errOut);
        free(expTxt);
    }

    // ENOENT = missing file, if the file is missing, don't print the message
    if (remove("out.out") != 0 && errno != ENOENT) printf("`out.out` could not be deleted.\n");
    if (remove("err.out") != 0 && errno != ENOENT) printf("`err.out` could not be deleted.\n");

    printf("TOTAL SUCCEEDED: %zu | TOTAL FAILED: %zu | TOTAL TESTED: %zu\n", fileCount - failCount, failCount, fileCount);

    return failCount > 0 ? 1 : 0;
}