
; Tiny assembly example for studiing the AST

;CONST1 = 7 + 10

;section text origin 0x4065

start: 
  mov a, [2*CONST1+ 69]
end: 
  jmp end


; init vectors are ignored for simplicity