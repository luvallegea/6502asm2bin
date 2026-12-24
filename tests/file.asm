; ============================================================================
; test_vga.asm  –  Fill display with white ($FF)
; ============================================================================
;
; Fills the entire 128×96 framebuffer ($3000 bytes) with $FF (white).
;
; Framebuffer base : $0C00
; Total bytes      : 128 × 96 = $3000  (48 pages of 256)
;
; Zero-page layout:
;   $00/$01  PTR   – 16-bit framebuffer pointer (lo / hi)
;   $02      PAGES – page counter
;
; Reset vector at $3FFA/$3FFB must point to $0600.
; ============================================================================

PTR   = $00
PAGES = $02
TEST_ABC = 1234
TEST_123 = %100

    .org $0600

start:
    LDA #$00
    STA PTR         ; lo byte of $0C00
    LDA #$0C
    STA PTR+1       ; hi byte of $0C00
    LDA #$30        ; 48 pages × 256 B = $3000 B
    STA PAGES

fill:
    LDY #$00
loop:
    LDA #$FF
    STA (PTR),Y
    INY
    BNE loop        ; repeat 256 times

    INC PTR+1       ; advance to next page
    DEC PAGES
    BNE fill

halt:
    JMP halt

; ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
; Vectors
; ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
    .org $3FFA
    .word $0000     ; NMI   vector (unused)
    .word start     ; RESET vector → $0600
    .word $0000     ; IRQ   vector (unused)
