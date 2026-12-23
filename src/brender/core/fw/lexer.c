/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "lexer.h"

#include "brprintf.h"
#include "file.h"
#include "fwsetup.h"
#include "resource.h"

#include "core/math/fixed.h"
#include "core/std/brstdlib.h"

#include "c2_stdlib.h"

// FUNCTION: CARMA2_HW 0x0052f3f0
// FUNCTION: CARMA2_SW 0x0052aa90
void C2_HOOK_CDECL lexerError(br_lexer* l, const char* string) {
}

// FUNCTION: CARMA2_HW 0x0052f390
// FUNCTION: CARMA2_SW 0x0052aa30
// FUNCTION: CARMA2_CHEAT 0x00534f80
br_lexer* C2_HOOK_CDECL BrLexerAllocate(br_lexer_keyword* keywords, int nkeywords) {
    br_lexer* l;

    l = BrResAllocate(fw.res, sizeof(br_lexer), BR_MEMORY_LEXER);
    if (l == NULL) {
        return NULL;
    }
    l->keywords = keywords;
    l->nkeywords = nkeywords;
    l->advance = lexerAdvance;
    l->source = NULL;
    l->string_buffer = BrResAllocate(l, 256, BR_MEMORY_LEXER);
    l->string_buffer_size = 256;
    l->error = lexerError;
    return l;
}

// FUNCTION: CARMA2_HW 0x0052f400
// FUNCTION: CARMA2_SW 0x0052aaa0
char C2_HOOK_CDECL BrLexerCommentSet(br_lexer* l, char eol_comment) {
    char old;

    old = l->eol_comment;
    l->eol_comment = eol_comment;
    return old;
}

// FUNCTION: CARMA2_HW 0x0052f410
// FUNCTION: CARMA2_SW 0x0052aab0
br_lexer_error_cbfn* C2_HOOK_CDECL BrLexerErrorSet(br_lexer* l, br_lexer_error_cbfn* error) {
    br_lexer_error_cbfn* old;

    old = l->error;
    if (error == NULL) {
        l->error = lexerError;
    } else {
        l->error = error;
    }
    return old == lexerError ? NULL : old;
}

// FUNCTION: CARMA2_HW 0x0052f450
// FUNCTION: CARMA2_SW 0x0052aaf0
// FUNCTION: CARMA2_CHEAT 0x00535040
void C2_HOOK_CDECL BrLexerFree(br_lexer* l) {

    BrResFree(l);
}

// FUNCTION: CARMA2_HW 0x0052f4f0
// FUNCTION: CARMA2_SW 0x0052ab90
// FUNCTION: CARMA2_CHEAT 0x005350e0
void C2_HOOK_CDECL fileGetchar(br_lexer_source* source) {

    source->next = BrFileGetChar(source->ptr);
}

// FUNCTION: CARMA2_HW 0x0052f460
// FUNCTION: CARMA2_SW 0x0052ab00
br_error C2_HOOK_CDECL BrLexerPushFile(br_lexer* l, char* file) {
    br_lexer_source* s;
    void* f;
    int mode;

    mode = BR_FS_MODE_TEXT;
    f = BrFileOpenRead(file, 0, NULL, &mode);
    if (f == NULL) {
        return 0x1002;
    }
    s = BrResAllocate(l, sizeof(br_lexer_source), BR_MEMORY_LEXER);
    if (s == NULL) {
        return 0x1003;
    }
    BrResAdd(s, f);
    s->name = file;
    s->line = 1;
    s->getchar = fileGetchar;
    s->ptr = f;
    s->getchar(s);
    s->prev = l->source;
    l->source = s;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052f570
// FUNCTION: CARMA2_SW 0x0052ac10
// FUNCTION: CARMA2_CHEAT 0x00535160
void C2_HOOK_CDECL stringGetchar(br_lexer_source* source) {
    char* cp;

    cp = source->ptr;
    if (cp != NULL && *cp != '\0') {
        source->next = *cp;
        source->ptr = cp + 1;
    } else {
        source->next = -1;
    }
}

// FUNCTION: CARMA2_HW 0x0052f510
// FUNCTION: CARMA2_SW 0x0052abb0
// FUNCTION: CARMA2_CHEAT 0x00535100
br_error C2_HOOK_CDECL BrLexerPushString(br_lexer* l, char* string, char* name) {
    br_lexer_source* s;

    s = BrResAllocate(l, sizeof(br_lexer_source), BR_MEMORY_LEXER);
    if (s == NULL) {
        return 0x1003;
    }
    s->name = name;
    s->line = 1;
    s->getchar = stringGetchar;
    s->ptr = string;
    s->getchar(s);
    s->prev = l->source;
    l->source = s;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052f5a0
// FUNCTION: CARMA2_SW 0x0052ac40
br_lexer_source* C2_HOOK_CDECL BrLexerPop(br_lexer* l) {
    br_lexer_source* s;

    s = l->source;
    if (s == NULL) {
        return NULL;
    }
    l->source = s->prev;
    BrResFree(s);
    return s;
}

// FUNCTION: CARMA2_HW 0x0052f5c0
// FUNCTION: CARMA2_SW 0x0052ac60
// FUNCTION: CARMA2_CHEAT 0x005351b0
void C2_HOOK_STDCALL lexerAdvance(br_lexer* l) {
    int n;
    br_boolean got_point;

    for (;;) {
        if (l->source == NULL) {
            l->current.id = T_EOF;
            return;
        }

        if (l->source->next == -1) {
            BrLexerPop(l);
            continue;
        } else if (l->eol_comment != '\0' && l->source->next == l->eol_comment) {
            for (;;) {
                l->source->getchar(l->source);
                if (l->source->next == '\n' || l->source->next == -1) {
                    break;
                }
            }
            continue;
        } else if (l->source->next == '\n') {
            l->source->line++;
            l->source->getchar(l->source);
            continue;
        } else if (l->source->next == '"') {
            n = 0;
            for (n = 0; n < l->string_buffer_size;) {
                l->source->getchar(l->source);
                if (l->source->next == '"' || l->source->next == '\n' || l->source->next == -1) {
                    break;
                }
                l->string_buffer[n++] = (char)l->source->next;
            }
            if (l->source->next != '"') {
                l->current.id = T_ERROR;
                l->current.v.string = "Unterminated string";
                l->source->getchar(l->source);
                return;
            }
            l->string_buffer[n] = '\0';
            l->current.v.string = l->string_buffer;
            l->current.id = T_STRING;
            l->source->getchar(l->source);
            return;
        } else if (BrIsSpace(l->source->next) || l->source->next == '\x1a') {
            l->source->getchar(l->source);
            continue;
        } else if (BrIsAlpha(l->source->next) || l->source->next == '_') {
            l->string_buffer[0] = (char)l->source->next;
            for (n = 1; n < l->string_buffer_size - 1;) {
                l->source->getchar(l->source);
                if (!(BrIsAlpha(l->source->next) || BrIsDigit(l->source->next) || l->source->next == '_')) {
                    break;
                }
                l->string_buffer[n++] = (char)l->source->next;
            }
            l->string_buffer[n] = '\0';
            l->current.v.string = l->string_buffer;
            for (n = 0; n < l->nkeywords; n++) {
                if (l->keywords[n].name[0] == l->string_buffer[0] && BrStrICmp(l->keywords[n].name, l->string_buffer) == 0) {
                    l->current.id = l->keywords[n].id;
                    return;
                }
            }
            l->current.id = T_IDENT;
            l->current.v.string = l->string_buffer;
            return;
        } else if (BrIsDigit(l->source->next)) {
            l->string_buffer[0] = (char)l->source->next;
            l->source->getchar(l->source);
            got_point = 0;
            for (n = 1; n < l->string_buffer_size - 1; n++) {
                switch (l->source->next) {
                case '0': case '1': case '2': case '3': case '4': case '5':
                case '6': case '7': case '8': case '9': case 'x': case 'X':
                case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
                case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
                    l->string_buffer[n] = (char)l->source->next;
                    l->source->getchar(l->source);
                    break;
                case '.':
                    got_point = 1;
                    l->string_buffer[n] = (char)l->source->next;
                    l->source->getchar(l->source);
                    break;
                default:
                    goto done;
                }
            }
done:
            l->string_buffer[n] = '\0';
            if (got_point) {
                l->current.v.real = BrStrToF(l->string_buffer, NULL);
                l->current.id = T_REAL;
                return;
            } else {
                l->current.v.integer = BrStrToL(l->string_buffer, NULL, 0);
                l->current.id = T_INTEGER;
                return;
            }
        } else if (BrIsPrint(l->source->next)) {
            l->current.id = l->source->next;
            l->source->getchar(l->source);
            return;
        } else {
            l->current.id = T_ERROR;
        }
        l->current.v.string = "Unexpected character";
        l->source->getchar(l->source);
        return;
    }
}

void C2_HOOK_STDCALL lexerAdvanceDump(br_lexer* l) {
    abort();
}

// FUNCTION: CARMA2_HW 0x0052f950
// FUNCTION: CARMA2_SW 0x0052aff0
br_error C2_HOOK_CDECL BrLexerDumpSet(br_lexer* l, br_putline_cbfn* putline, void* putline_arg) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0052f960
// FUNCTION: CARMA2_SW 0x0052b000
// FUNCTION: CARMA2_CHEAT 0x00535550
void C2_HOOK_CDECL BrLexerTokenError(br_lexer* l, br_lexer_token_id t) {
    int i;
    char tmp[256];

    if (l->current.id != T_ERROR) {
        switch (t) {
        case T_EOF:
            l->error(l, "expected end of file");
            break;
        case T_ERROR:
            l->error(l, l->current.v.string);
            break;
        case T_IDENT:
            l->error(l, "expected an identifier");
            break;
        case T_STRING:
            l->error(l, "expected a string");
            break;
        case T_INTEGER:
            l->error(l, "expected an integer");
            break;
        case T_REAL:
            l->error(l, "expected a real number");
            break;
        default:
            if (t >= 0x80) {
                for (i = 0; i < l->nkeywords; i++) {
                    if (l->keywords[i].id == t) {
                        break;
                    }
                }
                if (i < l->nkeywords) {
                    BrSprintfN(tmp, sizeof(tmp), "expected '%s'", l->keywords[i].name);
                } else {
                    BrSprintfN(tmp, sizeof(tmp), "expected unknown keyword %d", t);
                }
            } else {
                if (BrIsPrint(t) != 0) {
                    BrSprintfN(tmp, sizeof(tmp), "expected '%c'", t);
                } else {
                    BrSprintfN(tmp, sizeof(tmp), "expected unknown token %d", t);
                }
            }
            l->error(l, tmp);
            break;
        }
    }

    while (l->current.id != t && l->current.id != T_EOF) {
        l->advance(l);
    }
}

// FUNCTION: CARMA2_HW 0x0052fa90
// FUNCTION: CARMA2_SW 0x0052b130
void C2_HOOK_CDECL BrLexerPosition(br_lexer* l, char* buf, br_size_t buf_size) {

    if ((l->source != NULL) && (l->source->name != NULL)) {
        BrSprintfN(buf, buf_size, "%s:%d ", l->source->name, l->source->line);
    } else {
        *buf = '\0';
    }
}

// FUNCTION: CARMA2_HW 0x0052fad0
// FUNCTION: CARMA2_SW 0x0052b170
// FUNCTION: CARMA2_CHEAT 0x005356c0
br_fixed_ls C2_HOOK_CDECL BrParseFixed(br_lexer* l) {
    br_boolean neg;
    br_fixed_ls x;

    neg = 0;
    if (l->current.id == T_PLUS) {
        l->advance(l);
    }
    if (l->current.id == T_DASH) {
        neg = 1;
        l->advance(l);
    }
    if (l->current.id == T_REAL) {
        x = BrFloatToFixed(l->current.v.real);
        l->advance(l);
    } else if (l->current.id == T_INTEGER) {
        x = BrIntToFixed(l->current.v.integer);
        l->advance(l);
    } else {
        l->error(l, "expecting a fixed");
        l->advance(l);
        x = 0;
    }
    if (neg) {
        x = -x;
    }
    return x;
}

// FUNCTION: CARMA2_HW 0x0052fb40
// FUNCTION: CARMA2_SW 0x0052b1e0
// FUNCTION: CARMA2_CHEAT 0x00535730
inline br_float C2_HOOK_CDECL BrParseFloat(br_lexer* l) {
    br_boolean neg;
    br_float f;

    neg = 0;
    if (l->current.id == T_PLUS) {
        l->advance(l);
    }
    if (l->current.id == T_DASH) {
        neg = 1;
        l->advance(l);
    }
    if (l->current.id == T_REAL) {
        f = l->current.v.real;
        l->advance(l);
    } else if (l->current.id == T_INTEGER) {
        f = (float)l->current.v.integer;
        l->advance(l);
    } else {
        l->error(l, "expecting a float");
        l->advance(l);
        f = 0.0f;
    }
    if (neg) {
        f = -f;
    }
    return f;
}

// FUNCTION: CARMA2_HW 0x0052fbb0
// FUNCTION: CARMA2_SW 0x0052b250
br_int_32 C2_HOOK_CDECL BrParseInteger(br_lexer* l) {
    br_boolean neg;
    br_int_32 i;

    if (l->current.id == T_PLUS) {
        l->advance(l);
    }
    neg = l->current.id == T_DASH;
    if (neg) {
        l->advance(l);
    }
    if (l->current.id == T_INTEGER) {
        i = l->current.v.integer;
        l->advance(l);
    } else {
        l->error(l, "expecting an integer");
        l->advance(l);
        i = 0;
    }
    if (neg) {
        return -i;
    }
    return i;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0052fc00
// FUNCTION: CARMA2_SW 0x0052b2a0
// FUNCTION: CARMA2_CHEAT 0x005357f0
br_int_32 C2_HOOK_CDECL BrParseVectorFixed(br_lexer* l, br_fixed_ls* v, br_int_32 max) {
    int n;

    if (l->current.id != T_LSQUARE) {
        BrLexerTokenError(l, T_LSQUARE);
    } else {
        l->advance(l);
    }

    for (n = 0; n < max; n++) {
#ifdef BRENDER_FIX_BUGS
        if (l->current.id == T_RSQUARE) {
            break;
        }
#endif
        *v++ = BrParseFixed(l);

        if (l->current.id == T_RSQUARE) {
            break;
        }
        if (l->current.id != T_COMMA) {
            BrLexerTokenError(l, T_COMMA);
        } else {
            l->advance(l);
        }
    }

    if (l->current.id != T_RSQUARE) {
        BrLexerTokenError(l, T_RSQUARE);
    } else {
        l->advance(l);
    }
    return n + 1;
}

// FUNCTION: CARMA2_HW 0x0052fc90
// FUNCTION: CARMA2_SW 0x0052b330
// FUNCTION: CARMA2_CHEAT 0x00535880
br_int_32 C2_HOOK_CDECL BrParseVectorFloat(br_lexer* l, br_float* v, br_int_32 max) {
    int n;

    if (l->current.id != T_LSQUARE) {
        BrLexerTokenError(l, T_LSQUARE);
    } else {
        l->advance(l);
    }

    for (n = 0; n < max; n++) {
#ifdef BRENDER_FIX_BUGS
        if (l->current.id == T_RSQUARE) {
            break;
        }
#endif
        *v++ = BrParseFloat(l);

        if (l->current.id == T_RSQUARE) {
            break;
        }
        if (l->current.id != T_COMMA) {
            BrLexerTokenError(l, T_COMMA);
        } else {
            l->advance(l);
        }
    }

    if (l->current.id != T_RSQUARE) {
        BrLexerTokenError(l, T_RSQUARE);
    } else {
        l->advance(l);
    }
    return n + 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0052fd80
// FUNCTION: CARMA2_SW 0x0052b420
// FUNCTION: CARMA2_CHEAT 0x00535970
br_int_32 C2_HOOK_CDECL BrParseMatrixFixed(br_lexer* l, br_fixed_ls* m, br_int_32 width, br_int_32 max_h) {
    int n;

    if (l->current.id != T_LSQUARE) {
        BrLexerTokenError(l, T_LSQUARE);
    } else {
        l->advance(l);
    }

    for (n = 0; n < max_h; n++, m += width) {
#ifdef BRENDER_FIX_BUGS
        if (l->current.id == T_RSQUARE) {
            break;
        }
#endif
        BrParseVectorFixed(l, m, width);

        if (l->current.id == T_RSQUARE) {
            break;
        }

        if (l->current.id != T_COMMA) {
            BrLexerTokenError(l, T_COMMA);
        } else {
            l->advance(l);
        }
    }

    if (l->current.id != T_RSQUARE) {
        BrLexerTokenError(l, T_RSQUARE);
    } else {
        l->advance(l);
    }

    return n;
}

// FUNCTION: CARMA2_HW 0x0052fe10
// FUNCTION: CARMA2_SW 0x0052b4b0
// FUNCTION: CARMA2_CHEAT 0x00535a00
br_int_32 C2_HOOK_CDECL BrParseMatrixFloat(br_lexer* l, br_float* m, br_int_32 width, br_int_32 max_h) {
    int n;

    if (l->current.id != T_LSQUARE) {
        BrLexerTokenError(l, T_LSQUARE);
    } else {
        l->advance(l);
    }

    for (n = 0; n < max_h; n++, m += width) {
#ifdef BRENDER_FIX_BUGS
        if (l->current.id == T_RSQUARE) {
            break;
        }
#endif
        BrParseVectorFloat(l, m, width);

        if (l->current.id == T_RSQUARE) {
            break;
        }

        if (l->current.id != T_COMMA) {
            BrLexerTokenError(l, T_COMMA);
        } else {
            l->advance(l);
        }
    }

    if (l->current.id != T_RSQUARE) {
        BrLexerTokenError(l, T_RSQUARE);
    } else {
        l->advance(l);
    }

    return n;
}
