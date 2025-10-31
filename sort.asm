DATA SEGMENT
ARRAY DB 50H, 2H, 10H, 40H, 30H
MSG1 DB 0DH,0AH,"SORTED ARRAY:$"
DATA ENDS

CODE SEGMENT
ASSUME CS:CODE, DS:DATA
START:
    MOV AX, DATA
    MOV DS, AX

    MOV CX, 04H        ; outer loop count = n-1 = 5-1 = 4

; ---------- Sorting Section ----------
OUTER:
    LEA SI, ARRAY
    MOV DX, CX

INNER:
    MOV AL, [SI]
    MOV BL, [SI+1]
    CMP AL, BL
    JBE SKIP_SWAP
    ; swap
    MOV [SI], BL
    MOV [SI+1], AL

SKIP_SWAP:
    INC SI
    DEC DX
    JNZ INNER
    LOOP OUTER

; ---------- Display Message ----------
    MOV AH, 09H
    LEA DX, MSG1
    INT 21H

; ---------- Display Sorted Array ----------
    LEA SI, ARRAY
    MOV CX, 05H          ; 5 elements

PRINT_LOOP:
    MOV AL, [SI]         ; get value
    CALL DISP_HEX        ; display as hex
    MOV DL, ' '          ; print space between numbers
    MOV AH, 02H
    INT 21H
    INC SI
    LOOP PRINT_LOOP

; ---------- Exit ----------
    MOV AH, 4CH
    INT 21H

; ---------- Subroutine to Display HEX Byte ----------
DISP_HEX PROC
    PUSH AX
    PUSH CX
    PUSH DX

    MOV BL, AL           ; copy value to BL
    MOV CL, 4
    SHR AL, CL           ; upper nibble
    CALL HEX_TO_ASCII
    MOV DL, AL
    MOV AH, 02H
    INT 21H

    MOV AL, BL           ; restore original byte
    AND AL, 0FH          ; lower nibble
    CALL HEX_TO_ASCII
    MOV DL, AL
    MOV AH, 02H
    INT 21H

    POP DX
    POP CX
    POP AX
    RET
DISP_HEX ENDP

; ---------- Convert 0–15 → ASCII ----------
HEX_TO_ASCII PROC
    CMP AL, 09
    JBE ADD30
    ADD AL, 07H
ADD30:
    ADD AL, 30H
    RET
HEX_TO_ASCII ENDP

CODE ENDS
END START




DATA SEGMENT
ARRAY DB 50H, 20H, 10H, 40H, 30H
MSG DB "SORTING DONE$"
DATA ENDS

CODE SEGMENT
ASSUME CS:CODE, DS:DATA
START:
    MOV AX, DATA
    MOV DS, AX

    MOV CX, 04H        ; outer loop count = n-1 = 5-1 = 4

OUTER:
    LEA SI, ARRAY      ; point to start of array
    MOV DX, CX         ; copy outer count to DX (inner loop counter)

INNER:
    MOV AL, [SI]       ; get current element
    MOV BL, [SI+1]     ; get next element
    CMP AL, BL         ; compare them
    JBE SKIP_SWAP      ; if AL <= BL, no swap needed
    ; SWAP
    MOV [SI], BL
    MOV [SI+1], AL

SKIP_SWAP:
    INC SI             ; move to next pair
    DEC DX             ; decrease inner loop count
    JNZ INNER          ; repeat inner loop if DX != 0

    LOOP OUTER         ; repeat outer loop

; Print message
    MOV AH, 09H
    LEA DX, MSG
    INT 21H

; Exit program
    MOV AH, 4CH
    INT 21H

CODE ENDS
END START
