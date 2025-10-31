DATA SEGMENT
ARRAY DB 10H, 20H, 30H, 40H, 50H
MSG1 DB "FOUND$"
MSG2 DB "NOT FOUND$"
ITEM DB 30H        ; element to search
DATA ENDS

CODE SEGMENT
ASSUME CS:CODE, DS:DATA
START:
    MOV AX, DATA
    MOV DS, AX

    MOV AL, ITEM     ; element to find
    LEA SI, ARRAY    ; point to array
    MOV CX, 05H      ; number of elements

SEARCH:
    MOV BL, [SI]     ; get array element
    CMP AL, BL       ; compare
    JE FOUND         ; if equal → found
    INC SI           ; next element
    LOOP SEARCH      ; repeat until CX = 0

NOT_FOUND:
    MOV AH, 09H
    LEA DX, MSG2
    INT 21H
    JMP EXIT

FOUND:
    MOV AH, 09H
    LEA DX, MSG1
    INT 21H

EXIT:
    MOV AH, 4CH
    INT 21H
CODE ENDS
END START
