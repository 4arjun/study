ASSUME CS:CODE, DS:DATA

DATA SEGMENT
    mystring DB 'paul thomas$'
    string1 DB 'palindrome$'
    string2 DB 'not palindrome$'
DATA ENDS

CODE SEGMENT
START:
    MOV AX, DATA
    MOV DS, AX

    LEA SI, mystring   ; SI points to start of string
    LEA DI, mystring   ; DI also points to start (we’ll move DI to end later)

; --- Find the end of the string (before '$') ---
FIND_END:
    MOV AL, [DI]
    CMP AL, '$'        ; check if end of string
    JZ GOT_END
    INC DI             ; move to next character
    JMP FIND_END

; --- Now DI points to '$', so move one step back ---
GOT_END:
    DEC DI

; --- Compare from start (SI) and end (DI) ---
CHECK:
    CMP SI, DI
    JAE PALINDROME     ; if SI >= DI, done → palindrome
    MOV AL, [SI]       ; get left char
    MOV BL, [DI]       ; get right char
    CMP AL, BL
    JNZ NOTPAL         ; if mismatch → not palindrome
    INC SI             ; move forward
    DEC DI             ; move backward
    JMP CHECK

; --- Palindrome found ---
PALINDROME:
    MOV AH, 09H
    LEA DX, string1
    INT 21H
    JMP EXIT

; --- Not palindrome ---
NOTPAL:
    MOV AH, 09H
    LEA DX, string2
    INT 21H

; --- Exit program ---
EXIT:
    MOV AH, 4CH
    INT 21H

CODE ENDS
END START
