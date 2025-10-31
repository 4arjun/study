2000  MOV SI,3000
2003  MOV DI,4000
2006  MOV AX,[SI]
2008  INC SI
2009  INC SI
200A  MOV BX,[SI]
200C  ADD AX,BX
200E  JNC 2015
2010  MOV [DI],0001
2013  JMP 2018
2015  MOV [DI],0000
2018  INC DI
2019  MOV [DI],AX
201B  HLT


0400 MOV SI,3000  
0403 MOV DI,4000  
0406 MOV AX,[SI]  
0408 INC SI  
0409 INC SI  
040A MOV BX,[SI]  
040C SUB AX,BX  
040E MOV [DI],AX  
0410 HLT



0400  MOV SI,3000H  
0403  MOV DI,4000H  
0406  MOV AX,[SI]      ; Load first 16-bit number (dividend)
0408  INC SI  
0409  INC SI           ; Point to next 16-bit number
040A  MOV BX,[SI]      ; Load second 16-bit number (divisor)
040C  DIV BX           ; AX ÷ BX → Quotient in AX, Remainder in DX
040E  MOV [DI],AX      ; Store quotient at 4000H
0410  INC DI  
0411  INC DI  
0412  MOV [DI],DX      ; Store remainder at 4002H
0414  HLT



2000  MOV SI,3000
2003  MOV DI,4000
2006  MOV AX,[SI]
2008  INC SI
2009  INC SI
200A  MOV BX,[SI]
200C  MUL BX
200E  MOV [DI],AX
2010  INC DI
2011  INC DI
2012  MOV [DI],DX
2014  HLT



0400  MOV SI,500
0403  MOV CL,[SI]
0405  DEC CL
0407  MOV SI,500
040A  MOV CH,[SI]
040C  DEC CH
040E  INC SI
040F  MOV AL,[SI]
0411  INC SI
0412  CMP AL,[SI]
0414  JC 41C
0416  XCHG AL,[SI]
0418  DEC SI
0419  XCHG AL,[SI]
041B  INC SI
041C  DEC CH
041E  JNZ 40F
0420  DEC CL
0422  JNZ 407
0424  HLT



0400  MOV SI,500      ; Starting address of data block
0403  MOV CL,[SI]     ; Load number of elements (count)
0405  INC SI          ; Move to first data element
0406  MOV AL,[600]    ; Load the key value to search (stored at 600H)
0409  MOV CH,00       ; Initialize flag = 0 (not found)
040B  CMP AL,[SI]     ; Compare key with current element
040D  JE 0415         ; If equal, jump to FOUND
040F  INC SI          ; Move to next element
0410  DEC CL          ; Decrease count
0411  JNZ 040B        ; If not zero, repeat loop
0413  JMP 0419        ; If loop ends, jump to NOT FOUND
0415  MOV CH,01       ; FOUND → set flag = 1
0417  JMP 041B        ; Jump to end
0419  MOV CH,00       ; NOT FOUND → keep flag = 0
041B  HLT
