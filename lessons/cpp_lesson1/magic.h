#pragma once

void do_magic(const char* p_txt)
{
//    printf("\n%s", p_txt);
//    Sleep(100);
}

struct s32
{
    int v;

    inline s32() { do_magic("()"); }
    inline ~s32() { do_magic("~()"); }
    inline s32(int x) { do_magic("(int)"); v = x; }
    inline s32(const s32 &x) { do_magic("(s32)"); v = x.v; }
    inline bool operator <(int x) { do_magic("<"); return v < x; }
    inline s32 operator -(int x) { do_magic("-"); return v - x; }
    inline s32 operator =(int x) { do_magic("=int"); return v = x; }
    inline s32 operator =(const s32& x) { do_magic("=s32"); return v = x.v; }
    inline s32 operator ++(int) { int _v = v; do_magic("++"); v++; return _v; }
};

inline s32 operator+(const s32& l, const s32& r) { do_magic("+"); return l.v + r.v; }

