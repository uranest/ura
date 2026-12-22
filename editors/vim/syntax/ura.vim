" Vim syntax for Ura. Keep word lists in sync with syntaxes/ura.tmLanguage.json.

if exists("b:current_syntax")
  finish
endif

syntax case match

syntax keyword uraType bool i1 char unic i8 i16 i32 i64 i128 i256 u8 u16 u32 u64 u128 u256 f16 f32 f64 f80 f128 void
syntax keyword uraKeyword if elif else while for in break continue return match case default and or not is as
syntax keyword uraDecl fn proto struct enum spec mod template operator pub from use link type
syntax keyword uraBoolean True False
syntax keyword uraSelf self
syntax keyword uraBuiltin sizeof typeof assert clean isZero memory_alloc memory_copy memory_free

syntax match uraDirective /@\%(if\|elif\|else\|end\|error\|name\|version\|main\|entry\|script\|cmd\|dep\|url\|path\|heap\|run\)\>/
syntax match uraUraVar /\<ura::\%(line\|filename\|function\|argc\|argv\)\>/
syntax match uraFunction /\<\%(fn\|proto\)\s\+\zs[A-Za-z_][A-Za-z0-9_]*\>/
syntax match uraStruct /\<\%(struct\|enum\|spec\|mod\|type\)\s\+\zs[A-Za-z_][A-Za-z0-9_]*\>/
syntax match uraTypeName /\<[A-Z][A-Za-z0-9_]*\>/
syntax match uraNumber /\<\d\%(_\?\d\)*\%( \d\{3}\)*\%(\.\d\%(_\?\d\)*\%( \d\{3}\)*\)\?\%([eE][+-]\?\d\%(_\?\d\)*\)\?f\%(16\|32\|64\|80\|128\)\?\>/
syntax match uraOperator /+\|-\|\*\|\/\|%\|=\|==\|!=\|<=\|>=\|<\|>\|+=\|-=\|\*=\|\/=\|%=\|&&\|||/
syntax match uraColon /:/

syntax region uraComment start="//" end="$" contains=uraTodo
syntax region uraBlockComment start="/\*" end="\*/" contains=uraTodo
syntax keyword uraTodo TODO FIXME XXX contained
syntax region uraString start=+"+ skip=+\\"+ end=+"+ contains=uraEscape
syntax region uraChar start=+'+ skip=+\\'+ end=+'+ contains=uraEscape
syntax match uraEscape /\\[ntrbfvae0?"'\\]/ contained

highlight default link uraType Type
highlight default link uraKeyword Keyword
highlight default link uraDecl Define
highlight default link uraBoolean Boolean
highlight default link uraSelf Identifier
highlight default link uraBuiltin Function
highlight default link uraDirective PreProc
highlight default link uraUraVar Identifier
highlight default link uraFunction Function
highlight default link uraStruct Structure
highlight default link uraTypeName Type
highlight default link uraNumber Number
highlight default link uraOperator Operator
highlight default link uraColon Delimiter
highlight default link uraComment Comment
highlight default link uraBlockComment Comment
highlight default link uraTodo Todo
highlight default link uraString String
highlight default link uraChar Character
highlight default link uraEscape SpecialChar

let b:current_syntax = "ura"
