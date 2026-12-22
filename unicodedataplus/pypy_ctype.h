#ifndef __PYPY_SHIMS_H__
#define __PYPY_SHIMS_H__

#ifdef PYPY_VERSION

PyAPI_DATA(const unsigned char) _Py_ctype_toupper[256];
#define Py_TOUPPER(c) (_Py_ctype_toupper[Py_CHARMASK(c)])

/* PyPy 3.12 declares PyOS_strnicmp but raises NotImplementedError. */
#undef PyOS_strnicmp
#define PyOS_strnicmp unicodedataplus_strnicmp
static inline int
unicodedataplus_strnicmp(const char *a, const char *b, size_t size)
{
    for (size_t i = 0; i < size; i++) {
        int diff = Py_TOUPPER(a[i]) - Py_TOUPPER(b[i]);
        if (diff || !a[i]) {
            return diff;
        }
    }
    return 0;
}

#endif

#endif
