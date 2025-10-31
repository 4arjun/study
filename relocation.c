#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char bit[50]; // for converted binary bitmask

void convert(char h[12]) {
    int i;
    strcpy(bit, "");
    for (i = 0; h[i] != '\0'; i++) {
        switch (h[i]) {
            case '0': strcat(bit, "0000"); break;
            case '1': strcat(bit, "0001"); break;
            case '2': strcat(bit, "0010"); break;
            case '3': strcat(bit, "0011"); break;
            case '4': strcat(bit, "0100"); break;
            case '5': strcat(bit, "0101"); break;
            case '6': strcat(bit, "0110"); break;
            case '7': strcat(bit, "0111"); break;
            case '8': strcat(bit, "1000"); break;
            case '9': strcat(bit, "1001"); break;
            case 'A': strcat(bit, "1010"); break;
            case 'B': strcat(bit, "1011"); break;
            case 'C': strcat(bit, "1100"); break;
            case 'D': strcat(bit, "1101"); break;
            case 'E': strcat(bit, "1110"); break;
            case 'F': strcat(bit, "1111"); break;
        }
    }
}

int main() {
    char input[10], relocbit, ch, progname[10], bitmask[12];
    int start, len, i, address, opcode, addr, actualadd, tlen;
    int progaddr, length;
    FILE *fp1, *fp2;

    printf("\nEnter the actual starting address (in HEX): ");
    scanf("%x", &start);

    fp1 = fopen("RLIN.txt", "r");
    if (!fp1) {
        printf("Error: Cannot open RLIN.txt\n");
        return 1;
    }

    fp2 = fopen("output.txt", "w");
    if (!fp2) {
        printf("Error: Cannot create output.txt\n");
        fclose(fp1);
        return 1;
    }

    if (fscanf(fp1, "%s", input) == EOF) {
        printf("Error: Empty input file\n");
        fclose(fp1);
        fclose(fp2);
        return 1;
    }

    fprintf(fp2, " ----------------------------\n");
    fprintf(fp2, " ADDRESS\tCONTENT\n");
    fprintf(fp2, " ----------------------------\n");

    while (!feof(fp1) && strcmp(input, "E") != 0) {
        if (strcmp(input, "H") == 0) {
            fscanf(fp1, "%s", progname);
            fscanf(fp1, "%x", &progaddr);
            fscanf(fp1, "%x", &length);
            fscanf(fp1, "%s", input);
        }
        else if (strcmp(input, "T") == 0) {
            if (fscanf(fp1, "%x %x %s", &address, &tlen, bitmask) != 3) break;

            address += start;
            convert(bitmask);

            int instr_count = tlen / 3;
            len = strlen(bit);
            if (len < instr_count) instr_count = len;  // safety

            for (i = 0; i < instr_count; i++) {
                if (fscanf(fp1, "%x %x", &opcode, &addr) != 2) break;
                relocbit = bit[i];
                if (relocbit == '0')
                    actualadd = addr;
                else
                    actualadd = addr + start;
                fprintf(fp2, "\n %04X\t\t%02X%04X", address, opcode, actualadd);
                address += 3;
            }

            if (fscanf(fp1, "%s", input) == EOF) break;  // safe re-read
        }
        else {
            if (fscanf(fp1, "%s", input) == EOF) break; // skip unrecognized lines
        }
    }

    fprintf(fp2, "\n ----------------------------\n");
    fclose(fp1);
    fclose(fp2);

    printf("\n\nThe contents of output file (output.txt):\n\n");
    fp2 = fopen("output.txt", "r");
    while ((ch = fgetc(fp2)) != EOF)
        putchar(ch);
    fclose(fp2);
    printf("\n");

    return 0;
}
