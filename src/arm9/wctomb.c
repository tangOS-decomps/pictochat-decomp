// decomp: module=unk_autoload_0 addr=0x02332d94 name=wctomb
typedef unsigned short wchar_t;

typedef struct _loc_ctype_cmpt {
    void *decode_mb;
    int (*encode_wc)(char *s, wchar_t wchar);
} _loc_ctype_cmpt;

struct __locale {
    char unk_00[8];
    _loc_ctype_cmpt *ctype_cmpt_ptr;
};

extern struct __locale G_02369e9c;     // _current_locale

int wctomb(char *s, wchar_t wchar)
{
    return G_02369e9c.ctype_cmpt_ptr->encode_wc(s, wchar);
}
