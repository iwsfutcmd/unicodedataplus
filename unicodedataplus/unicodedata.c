/* ------------------------------------------------------------------------

   unicodedata -- Provides access to the Unicode database.

   Data was extracted from the UnicodeData.txt file.
   The current version number is reported in the unidata_version constant.

   Written by Marc-Andre Lemburg (mal@lemburg.com).
   Modified for Python 2.0 by Fredrik Lundh (fredrik@pythonware.com)
   Modified by Martin v. Löwis (martin@v.loewis.de)

   Copyright (c) Corporation for National Research Initiatives.

   ------------------------------------------------------------------------ */

#if PY_MINOR_VERSION < 13
#define PY_SSIZE_T_CLEAN
#endif

// a slightly goofy hack to make the argument clinic work right
#define Py_LIMITED_API
#undef Py_LIMITED_API
#include "Python.h"
#include "pycore_ucnhash.h"       // _PyUnicode_Name_CAPI
#include "unicodectype.h"

#include <stdbool.h>
#include <stddef.h>               // offsetof()

#undef Py_UNICODE_TODECIMAL
#undef Py_UNICODE_TODIGIT
#undef Py_UNICODE_TONUMERIC
#define Py_UNICODE_TODECIMAL(ch) _PyUnicodePlus_ToDecimalDigit(ch)
#define Py_UNICODE_TODIGIT(ch) _PyUnicodePlus_ToDigit(ch)
#define Py_UNICODE_TONUMERIC(ch) _PyUnicodePlus_ToNumeric(ch)

#if PY_MINOR_VERSION < 12
#include "structmember.h"
#define Py_READONLY    READONLY
#define Py_T_STRING    T_STRING
#define Py_T_OBJECT_EX T_OBJECT_EX
#define Py_T_PYSSIZET  T_PYSSIZET
#endif

#if PY_MINOR_VERSION < 11
#define _Py_CAST(type, expr) ((type)(expr))
#define _PyCFunction_CAST(func) \
    _Py_CAST(PyCFunction, _Py_CAST(void(*)(void), (func)))
#endif

#ifdef PYPY_VERSION
/* PyPy can ignore Py_TPFLAGS_DISALLOW_INSTANTIATION for heap types. */
static PyObject *
disallow_instantiation(PyTypeObject *type, PyObject *args, PyObject *kwargs)
{
    PyErr_Format(PyExc_TypeError, "cannot create '%s' instances", type->tp_name);
    return NULL;
}
#endif

/* helper macro to fixup start/end slice values */
#define ADJUST_INDICES(start, end, len) \
    do {                                \
        if (end > len) {                \
            end = len;                  \
        }                               \
        else if (end < 0) {             \
            end += len;                 \
            if (end < 0) {              \
                end = 0;                \
            }                           \
        }                               \
        if (start < 0) {                \
            start += len;               \
            if (start < 0) {            \
                start = 0;              \
            }                           \
        }                               \
    } while (0)

/*[clinic input]
module unicodedata
class unicodedata.UCD 'PreviousDBVersion *' '<not used>'
[clinic start generated code]*/
/*[clinic end generated code: output=da39a3ee5e6b4b0d input=e47113e05924be43]*/

/* character properties */

typedef struct {
    const unsigned char category;       /* index into
                                           _PyUnicodePlus_CategoryNames */
    const unsigned char combining;      /* combining class value 0 - 255 */
    const unsigned char bidirectional;  /* index into
                                           _PyUnicodePlus_BidirectionalNames */
    const unsigned char mirrored;       /* true if mirrored in bidir mode */
    const unsigned char east_asian_width;       /* index into
                                                   _PyUnicodePlus_EastAsianWidth */
    const unsigned char normalization_quick_check; /* see is_normalized() */
    const unsigned char grapheme_cluster_break; /* index into
                                                   _PyUnicodePlus_GraphemeBreakNames */
    const unsigned char incb;           /* index into
                                           _PyUnicodePlus_IndicConjunctBreakNames */
    const unsigned char ext_pict;       /* true if Extended_Pictographic */

} _PyUnicodePlus_DatabaseRecord;

typedef struct {
    const int script;         /* index into
                                           _PyUnicodePlus_Script */
    const int block;          /* index into
                                           _PyUnicodePlus_Block */
    const int script_extensions; /* index into
                                           _PyUnicodePlus_Script_Extensions */
    const int indic_positional_category; /* index into
                                           _PyUnicodePlus_Indic_Positional_Category */
    const int indic_syllabic_category;   /* index into
                                           _PyUnicodePlus_Indic_Syllabic_Category */
    const int word_break;   /* index into
                                           _PyUnicodePlus_Word_Break */
    const int sentence_break;   /* index into
                                           _PyUnicodePlus_Sentence_Break */
    const int line_break;   /* index into
                                           _PyUnicodePlus_Line_Break */
    const int vertical_orientation;   /* index into
                                           _PyUnicodePlus_Vertical_Orientation */
    const int age;            /* index into
                                           _PyUnicodePlus_Age */
} _PyUnicodePlus_PropertySet;

typedef struct {
    const unsigned char total_strokes_g;  /* index into _PyUnicodePlus_TotalStrokes_G */
    const unsigned char total_strokes_t;  /* index into _PyUnicodePlus_TotalStrokes_T */
} _PyUnicodePlus_UnihanSet;

typedef struct change_record {
    /* sequence of fields should be the same as in merge_old_version */
    const unsigned char bidir_changed;
    const unsigned char category_changed;
    const unsigned char decimal_changed;
    const unsigned char mirrored_changed;
    const unsigned char east_asian_width_changed;
    const double numeric_changed;
} change_record;

/* data file generated by makeunicodedata.py */
#include "unicodedata_db.h"

static const _PyUnicodePlus_DatabaseRecord*
_getrecord_ex(Py_UCS4 code)
{
    int index;
    if (code >= 0x110000)
        index = 0;
    else {
        index = index1[(code>>SHIFT)];
        index = index2[(index<<SHIFT)+(code&((1<<SHIFT)-1))];
    }

    return &_PyUnicodePlus_Database_Records[index];
}

typedef struct {
    PyObject *SegmentType;
    PyObject *GraphemeBreakIteratorType;
} unicodedatastate;

static inline unicodedatastate *
get_unicodedata_state(PyObject *module)
{
    void *state = PyModule_GetState(module);
    assert(state != NULL);
    return (unicodedatastate *)state;
}


/* property set data file generated by makeunicodedata.py */
#include "unicodeprop_db.h"

static const _PyUnicodePlus_PropertySet*
_getpropset_ex(Py_UCS4 code)
{
    int index;
    if (code >= 0x110000)
        index = 0;
    else {
        index = prop_index1[(code>>PROP_SHIFT)];
        index = prop_index2[(index<<PROP_SHIFT)+(code&((1<<PROP_SHIFT)-1))];
    }

    return &_PyUnicodePlus_Property_Sets[index];
}

#include "unicodeunihan_db.h"

static const _PyUnicodePlus_UnihanSet*
_getunihanset_ex(Py_UCS4 code)
{
    int index;
    if (code >= 0x110000)
        index = 0;
    else {
        index = unihan_index1[(code>>UNIHAN_SHIFT)];
        index = unihan_index2[(index<<UNIHAN_SHIFT)+(code&((1<<UNIHAN_SHIFT)-1))];
    }

    return &_PyUnicodePlus_Unihan_Sets[index];
}
/* ------------- Previous-version API ------------------------------------- */
typedef struct previous_version {
    PyObject_HEAD
    const char *name;
    PyObject *property_value_aliases;
    PyObject *property_value_by_alias;
    const change_record* (*getrecord)(Py_UCS4);
    Py_UCS4 (*normalization)(Py_UCS4);
} PreviousDBVersion;

#define PreviousDBVersion_CAST(op)  ((PreviousDBVersion *)(op))

#if PY_MINOR_VERSION < 13
    #include "unicodedata.3.12.c.h"
#else
    #include "unicodedata.c.h"
#endif

#define get_old_record(self, v)    (PreviousDBVersion_CAST(self)->getrecord(v))

static PyMemberDef DB_members[] = {
        {"unidata_version", Py_T_STRING, offsetof(PreviousDBVersion, name), Py_READONLY},
        {"property_value_aliases", Py_T_OBJECT_EX, offsetof(PreviousDBVersion, property_value_aliases), Py_READONLY},
        {"property_value_by_alias", Py_T_OBJECT_EX, offsetof(PreviousDBVersion, property_value_by_alias), Py_READONLY},
        {NULL}
};

// Check if self is an unicodedata.UCD instance.
// If self is NULL (when the PyCapsule C API is used), return 0.
// PyModule_Check() is used to avoid having to retrieve the ucd_type.
// See unicodedata_functions comment to the rationale of this macro.
#define UCD_Check(self) (self != NULL && !PyModule_Check(self))

static PyObject*
new_previous_version(PyTypeObject *ucd_type,
                     const char*name, const change_record* (*getrecord)(Py_UCS4),
                     Py_UCS4 (*normalization)(Py_UCS4))
{
    PreviousDBVersion *self;
    self = PyObject_GC_New(PreviousDBVersion, ucd_type);
    if (self == NULL)
        return NULL;
    self->name = name;
    self->getrecord = getrecord;
    self->normalization = normalization;
    self->property_value_aliases = NULL;
    self->property_value_by_alias = NULL;
    PyObject_GC_Track(self);
    return (PyObject*)self;
}

#ifdef PYPY_VERSION
#include "pypy_ctype.h"
#endif

/* --- Module API --------------------------------------------------------- */

/*[clinic input]
unicodedata.UCD.decimal

    self: self
    chr: int(accept={str})
    default: object=NULL
    /

Converts a Unicode character into its equivalent decimal value.

Returns the decimal value assigned to the character chr as integer.
If no such value is defined, default is returned, or, if not given,
ValueError is raised.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_decimal_impl(PyObject *self, int chr,
                             PyObject *default_value)
/*[clinic end generated code: output=be23376e1a185231 input=933f8107993f23d0]*/
{
    int have_old = 0;
    long rc;
    Py_UCS4 c = (Py_UCS4)chr;

    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0) {
            /* unassigned */
            have_old = 1;
            rc = -1;
        }
        else if (old->decimal_changed != 0xFF) {
            have_old = 1;
            rc = old->decimal_changed;
        }
    }

    if (!have_old)
        rc = Py_UNICODE_TODECIMAL(c);
    if (rc < 0) {
        if (default_value == NULL) {
            PyErr_SetString(PyExc_ValueError,
                            "not a decimal");
            return NULL;
        }
        else {
            return Py_NewRef(default_value);
        }
    }
    return PyLong_FromLong(rc);
}

/*[clinic input]
unicodedata.UCD.digit

    self: self
    chr: int(accept={str})
    default: object=NULL
    /

Converts a Unicode character into its equivalent digit value.

Returns the digit value assigned to the character chr as integer.
If no such value is defined, default is returned, or, if not given,
ValueError is raised.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_digit_impl(PyObject *self, int chr, PyObject *default_value)
/*[clinic end generated code: output=96e18c950171fd2f input=e27d6e4565cd29f2]*/
{
    long rc;
    Py_UCS4 c = (Py_UCS4)chr;
    rc = Py_UNICODE_TODIGIT(c);
    if (rc < 0) {
        if (default_value == NULL) {
            PyErr_SetString(PyExc_ValueError, "not a digit");
            return NULL;
        }
        else {
            return Py_NewRef(default_value);
        }
    }
    return PyLong_FromLong(rc);
}

/*[clinic input]
unicodedata.UCD.numeric

    self: self
    chr: int(accept={str})
    default: object=NULL
    /

Converts a Unicode character into its equivalent numeric value.

Returns the numeric value assigned to the character chr as float.
If no such value is defined, default is returned, or, if not given,
ValueError is raised.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_numeric_impl(PyObject *self, int chr,
                             PyObject *default_value)
/*[clinic end generated code: output=53ce281fe85b10c4 input=fdf5871a5542893c]*/
{
    int have_old = 0;
    double rc;
    Py_UCS4 c = (Py_UCS4)chr;

    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0) {
            /* unassigned */
            have_old = 1;
            rc = -1.0;
        }
        else if (old->numeric_changed != 0.0) {
            have_old = 1;
            rc = old->numeric_changed;
        }
    }

    if (!have_old)
        rc = Py_UNICODE_TONUMERIC(c);
    if (rc == -1.0) {
        if (default_value == NULL) {
            PyErr_SetString(PyExc_ValueError, "not a numeric character");
            return NULL;
        }
        else {
            return Py_NewRef(default_value);
        }
    }
    return PyFloat_FromDouble(rc);
}

/*[clinic input]
unicodedata.UCD.category

    self: self
    chr: int(accept={str})
    /

Returns the general category assigned to the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_category_impl(PyObject *self, int chr)
/*[clinic end generated code: output=8571539ee2e6783a input=27d6f3d85050bc06]*/
{
    int index;
    Py_UCS4 c = (Py_UCS4)chr;
    index = (int) _getrecord_ex(c)->category;
    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed != 0xFF)
            index = old->category_changed;
    }
    return PyUnicode_FromString(_PyUnicodePlus_CategoryNames[index]);
}

/*[clinic input]
unicodedata.UCD.bidirectional

    self: self
    chr: int(accept={str})
    /

Returns the bidirectional class assigned to the character chr as string.

If no such value is defined, an empty string is returned.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_bidirectional_impl(PyObject *self, int chr)
/*[clinic end generated code: output=d36310ce2039bb92 input=b3d8f42cebfcf475]*/
{
    int index;
    Py_UCS4 c = (Py_UCS4)chr;
    index = (int) _getrecord_ex(c)->bidirectional;
    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0)
            index = 0; /* unassigned */
        else if (old->bidir_changed != 0xFF)
            index = old->bidir_changed;
    }
    return PyUnicode_FromString(_PyUnicodePlus_BidirectionalNames[index]);
}

/*[clinic input]
@permit_long_summary
unicodedata.UCD.combining -> int

    self: self
    chr: int(accept={str})
    /

Returns the canonical combining class assigned to the character chr as integer.

Returns 0 if no combining class is defined.
[clinic start generated code]*/

static int
unicodedata_UCD_combining_impl(PyObject *self, int chr)
/*[clinic end generated code: output=cad056d0cb6a5920 input=e05edfbb882ebfed]*/
{
    int index;
    Py_UCS4 c = (Py_UCS4)chr;
    index = (int) _getrecord_ex(c)->combining;
    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0)
            index = 0; /* unassigned */
    }
    return index;
}

/*[clinic input]
unicodedata.UCD.mirrored -> int

    self: self
    chr: int(accept={str})
    /

Returns the mirrored property assigned to the character chr as integer.

Returns 1 if the character has been identified as a "mirrored"
character in bidirectional text, 0 otherwise.
[clinic start generated code]*/

static int
unicodedata_UCD_mirrored_impl(PyObject *self, int chr)
/*[clinic end generated code: output=2532dbf8121b50e6 input=5dd400d351ae6f3b]*/
{
    int index;
    Py_UCS4 c = (Py_UCS4)chr;
    index = (int) _getrecord_ex(c)->mirrored;
    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0)
            index = 0; /* unassigned */
        else if (old->mirrored_changed != 0xFF)
            index = old->mirrored_changed;
    }
    return index;
}

/*[clinic input]
unicodedata.UCD.east_asian_width

    self: self
    chr: int(accept={str})
    /

Returns the east asian width assigned to the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_east_asian_width_impl(PyObject *self, int chr)
/*[clinic end generated code: output=484e8537d9ee8197 input=c4854798aab026e0]*/
{
    int index;
    Py_UCS4 c = (Py_UCS4)chr;
    index = (int) _getrecord_ex(c)->east_asian_width;
    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0)
            index = 0; /* unassigned */
        else if (old->east_asian_width_changed != 0xFF)
            index = old->east_asian_width_changed;
    }
    return PyUnicode_FromString(_PyUnicodePlus_EastAsianWidthNames[index]);
}

/* The extra properties share the current tables on both the module and
   ucd_3_2_0. Only CPython's legacy UCD methods have historical data. */
/*[clinic input]
unicodedata.UCD.script

    self: self
    chr: int(accept={str})
    /

Returns the script of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_script_impl(PyObject *self, int chr)
/*[clinic end generated code: output=b66bf2a44b193bbd input=b2d3d8b7c3f44c10]*/
{
    int index = _getpropset_ex(chr)->script;
    return PyUnicode_FromString(_PyUnicodePlus_ScriptNames[index]);
}

/*[clinic input]
unicodedata.UCD.block

    self: self
    chr: int(accept={str})
    /

Returns the block of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_block_impl(PyObject *self, int chr)
/*[clinic end generated code: output=d1a6fa2a441df78a input=cd752824be1b8313]*/
{
    int index = _getpropset_ex(chr)->block;
    return PyUnicode_FromString(_PyUnicodePlus_BlockNames[index]);
}

/*[clinic input]
unicodedata.UCD.script_extensions

    self: self
    chr: int(accept={str})
    /

Returns the script extensions of the character chr as a list of strings.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_script_extensions_impl(PyObject *self, int chr)
/*[clinic end generated code: output=5f72d9e14acbb33b input=239d3b9b1519b7f9]*/
{
    int index = _getpropset_ex(chr)->script_extensions;
    PyObject *scriptex_string = NULL;
    PyObject *divider = NULL;
    PyObject *se_list = NULL;
    if (!(scriptex_string = PyUnicode_FromString(_PyUnicodePlus_ScriptExtensionsSets[index]))) {
        goto exit;
    }
    if (!(divider = PyUnicode_FromString(" "))) {
        goto exit;
    }
    se_list = PyUnicode_Split(scriptex_string, divider, -1);

 exit:
    Py_CLEAR(divider);
    Py_CLEAR(scriptex_string);
    return se_list;
}

/*[clinic input]
unicodedata.UCD.indic_positional_category

    self: self
    chr: int(accept={str})
    /

Returns the Indic Positional Category of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_indic_positional_category_impl(PyObject *self, int chr)
/*[clinic end generated code: output=44d955f48cb0c0ae input=a4c97bb81c76cabb]*/
{
    int index = _getpropset_ex(chr)->indic_positional_category;
    return PyUnicode_FromString(_PyUnicodePlus_IndicPositionalCategoryNames[index]);
}

/*[clinic input]
unicodedata.UCD.indic_syllabic_category

    self: self
    chr: int(accept={str})
    /

Returns the Indic Syllabic Category of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_indic_syllabic_category_impl(PyObject *self, int chr)
/*[clinic end generated code: output=53cff8b0659473dd input=f361e4327f1f8df6]*/
{
    int index = _getpropset_ex(chr)->indic_syllabic_category;
    return PyUnicode_FromString(_PyUnicodePlus_IndicSyllabicCategoryNames[index]);
}

/*[clinic input]
unicodedata.UCD.word_break

    self: self
    chr: int(accept={str})
    /

Returns the Word Break property of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_word_break_impl(PyObject *self, int chr)
/*[clinic end generated code: output=c7dc4bfb8a58f7ec input=aa173ba46cc5393c]*/
{
    int index = _getpropset_ex(chr)->word_break;
    return PyUnicode_FromString(_PyUnicodePlus_WordBreakNames[index]);
}

/*[clinic input]
unicodedata.UCD.sentence_break

    self: self
    chr: int(accept={str})
    /

Returns the Sentence Break property of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_sentence_break_impl(PyObject *self, int chr)
/*[clinic end generated code: output=660396e821f6c079 input=b9f0f785ed99393a]*/
{
    int index = _getpropset_ex(chr)->sentence_break;
    return PyUnicode_FromString(_PyUnicodePlus_SentenceBreakNames[index]);
}

/*[clinic input]
unicodedata.UCD.line_break

    self: self
    chr: int(accept={str})
    /

Returns the Line Break property of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_line_break_impl(PyObject *self, int chr)
/*[clinic end generated code: output=54c6c702603901af input=856d2df6cb4b3159]*/
{
    int index = _getpropset_ex(chr)->line_break;
    return PyUnicode_FromString(_PyUnicodePlus_LineBreakNames[index]);
}

/*[clinic input]
@permit_long_summary
unicodedata.UCD.vertical_orientation

    self: self
    chr: int(accept={str})
    /

Returns the Vertical Orientation property of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_vertical_orientation_impl(PyObject *self, int chr)
/*[clinic end generated code: output=3a85e1bcac1318d7 input=c99766b36730a748]*/
{
    int index = _getpropset_ex(chr)->vertical_orientation;
    return PyUnicode_FromString(_PyUnicodePlus_VerticalOrientationNames[index]);
}

/*[clinic input]
unicodedata.UCD.age

    self: self
    chr: int(accept={str})
    /

Returns the Age property of the character chr as string.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_age_impl(PyObject *self, int chr)
/*[clinic end generated code: output=65b9ca0dc56b5516 input=57aa81559ef3dc45]*/
{
    int index = _getpropset_ex(chr)->age;
    return PyUnicode_FromString(_PyUnicodePlus_AgeNames[index]);
}

/*[clinic input]
@permit_long_summary
unicodedata.UCD.total_strokes

    self: self
    chr: int(accept={str})
    /
    source: str(c_default="\"G\"") = "G"

Returns the total number of strokes of a character as integer. The optional 'source' argument allows one to specify 'G' (Simplified) or 'T' (Traditional) stroke counts (default 'G') 

If no such value is defined, returns 0.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_total_strokes_impl(PyObject *self, int chr,
                                   const char *source)
/*[clinic end generated code: output=7e0cd192bf7636fe input=27c10ace3b9a1056]*/
{
    const _PyUnicodePlus_UnihanSet *record = _getunihanset_ex(chr);
    if (strcmp(source, "G") == 0) {
        return PyLong_FromLong(record->total_strokes_g);
    }
    else if (strcmp(source, "T") == 0) {
        return PyLong_FromLong(record->total_strokes_t);
    }
    else {
        PyErr_SetString(PyExc_ValueError, "source must be 'G' or 'T'");
        return NULL;
    }
}

#define SBase   0xAC00
#define LBase   0x1100
#define VBase   0x1161
#define TBase   0x11A7
#define LCount  19
#define VCount  21
#define TCount  28
#define NCount  (VCount*TCount)
#define SCount  (LCount*NCount)

/*[clinic input]
@permit_long_summary
unicodedata.UCD.decomposition

    self: self
    chr: int(accept={str})
    /

Returns the character decomposition mapping assigned to the character chr as string.

An empty string is returned in case no such mapping is defined.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_decomposition_impl(PyObject *self, int chr)
/*[clinic end generated code: output=7d699f3ec7565d27 input=84d628d1abfd01ec]*/
{
    char decomp[256];
    int code, index, count;
    size_t i;
    unsigned int prefix_index;
    Py_UCS4 c = (Py_UCS4)chr;

    code = (int)c;

    if (UCD_Check(self)) {
        const change_record *old = get_old_record(self, c);
        if (old->category_changed == 0)
#if PY_MINOR_VERSION < 13
        return PyUnicode_FromString(""); /* unassigned */
#else
        return Py_GetConstant(Py_CONSTANT_EMPTY_STR); /* unassigned */
#endif
    }

    // Hangul Decomposition.
    // See section 3.12.2, "Hangul Syllable Decomposition"
    // https://www.unicode.org/versions/latest/core-spec/chapter-3/#G56669
    if (SBase <= code && code < (SBase + SCount)) {
        int SIndex = code - SBase;
        int L = LBase + SIndex / NCount;
        int V = VBase + (SIndex % NCount) / TCount;
        int T = TBase + SIndex % TCount;
        if (T != TBase) {
            PyOS_snprintf(decomp, sizeof(decomp),
                          "%04X %04X %04X", L, V, T);
        }
        else {
            PyOS_snprintf(decomp, sizeof(decomp),
                          "%04X %04X", L, V);
        }
        return PyUnicode_FromString(decomp);
    }

    if (code < 0 || code >= 0x110000)
        index = 0;
    else {
        index = decomp_index1[(code>>DECOMP_SHIFT)];
        index = decomp_index2[(index<<DECOMP_SHIFT)+
                             (code&((1<<DECOMP_SHIFT)-1))];
    }

    /* high byte is number of hex bytes (usually one or two), low byte
       is prefix code (from*/
    count = decomp_data[index] >> 8;

    /* XXX: could allocate the PyString up front instead
       (strlen(prefix) + 5 * count + 1 bytes) */

    /* Based on how index is calculated above and decomp_data is generated
       from Tools/unicode/makeunicodedata.py, it should not be possible
       to overflow decomp_prefix. */
    prefix_index = decomp_data[index] & 255;
    assert(prefix_index < Py_ARRAY_LENGTH(decomp_prefix));

    /* copy prefix */
    i = strlen(decomp_prefix[prefix_index]);
    memcpy(decomp, decomp_prefix[prefix_index], i);

    while (count-- > 0) {
        if (i)
            decomp[i++] = ' ';
        assert(i < sizeof(decomp));
        PyOS_snprintf(decomp + i, sizeof(decomp) - i, "%04X",
                      decomp_data[++index]);
        i += strlen(decomp + i);
    }
    return PyUnicode_FromStringAndSize(decomp, i);
}

static void
get_decomp_record(PyObject *self, Py_UCS4 code, 
                  int *index, int *prefix, int *count)
{
    if (code >= 0x110000) {
        *index = 0;
    }
    else if (UCD_Check(self) 
            && get_old_record(self, code)->category_changed==0) {
        /* unassigned in old version */
        *index = 0;
    }
    else {
        *index = decomp_index1[(code>>DECOMP_SHIFT)];
        *index = decomp_index2[(*index<<DECOMP_SHIFT)+
                               (code&((1<<DECOMP_SHIFT)-1))];
    }

    /* high byte is number of hex bytes (usually one or two), low byte
       is prefix code (from*/
    *count = decomp_data[*index] >> 8;
    *prefix = decomp_data[*index] & 255;

    (*index)++;
}

/* Small combining runs are usually cheaper with insertion sort. */
#define CANONICAL_ORDERING_COUNTING_SORT_THRESHOLD 20

static void
canonical_ordering_sort_insertion(Py_UCS4 *data, Py_ssize_t length)
{
    for (Py_ssize_t i = 1; i < length; i++) {
        Py_UCS4 code = data[i];
        unsigned char combining = _getrecord_ex(code)->combining;
        Py_ssize_t j = i;

        while (j > 0) {
            Py_UCS4 previous = data[j - 1];
            if (_getrecord_ex(previous)->combining <= combining) {
                break;
            }
            data[j] = previous;
            j--;
        }
        if (j != i) {
            data[j] = code;
        }
    }
}

static void
canonical_ordering_sort_counting(Py_UCS4 *data, Py_ssize_t length,
                                 Py_UCS4 *sortbuf)
{
    Py_ssize_t counts[256] = {0};
    Py_ssize_t total = 0;

    for (Py_ssize_t i = 0; i < length; i++) {
        Py_UCS4 code = data[i];
        unsigned char combining = _getrecord_ex(code)->combining;
        counts[combining]++;
    }

    for (size_t i = 0; i < Py_ARRAY_LENGTH(counts); i++) {
        Py_ssize_t count = counts[i];
        counts[i] = total;
        total += count;
    }

    /* Reuse counts[] as the next output slot for each CCC. */
    for (Py_ssize_t i = 0; i < length; i++) {
        Py_UCS4 code = data[i];
        unsigned char combining = _getrecord_ex(code)->combining;
        sortbuf[counts[combining]++] = code;
    }
    memcpy(data, sortbuf, length * sizeof(Py_UCS4));
}

static PyObject*
nfd_nfkd(PyObject *self, PyObject *input, int k)
{
    PyObject *result;
    Py_UCS4 *output;
    Py_ssize_t i, o, osize;
    int input_kind;
    const void *input_data;
    /* Longest decomposition in Unicode 3.2: U+FDFA */
    Py_UCS4 stack[20];
    Py_ssize_t space, isize;
    int index, prefix, count, stackptr;
    unsigned char prev, cur;
    Py_UCS4 *sortbuf = NULL;
    Py_ssize_t sortbuflen = 0;

    stackptr = 0;
    isize = PyUnicode_GET_LENGTH(input);
    space = isize;
    /* Overallocate at most 10 characters. */
    if (space > 10) {
        if (space <= PY_SSIZE_T_MAX - 10)
            space += 10;
    }
    else {
        space *= 2;
    }
    osize = space;
    output = PyMem_NEW(Py_UCS4, space);
    if (!output) {
        PyErr_NoMemory();
        return NULL;
    }
    i = o = 0;
    input_kind = PyUnicode_KIND(input);
    input_data = PyUnicode_DATA(input);

    while (i < isize) {
        stack[stackptr++] = PyUnicode_READ(input_kind, input_data, i++);
        while(stackptr) {
            Py_UCS4 code = stack[--stackptr];
            /* Hangul Decomposition adds three characters in
               a single step, so we need at least that much room. */
            if (space < 3) {
                Py_UCS4 *new_output;
                osize += 10;
                space += 10;
                new_output = PyMem_Realloc(output, osize*sizeof(Py_UCS4));
                if (new_output == NULL) {
                    PyMem_Free(output);
                    PyErr_NoMemory();
                    return NULL;
                }
                output = new_output;
            }
            // Hangul Decomposition.
            // See section 3.12.2, "Hangul Syllable Decomposition"
            // https://www.unicode.org/versions/latest/core-spec/chapter-3/#G56669
            if (SBase <= code && code < (SBase+SCount)) {
                int SIndex = code - SBase;
                int L = LBase + SIndex / NCount;
                int V = VBase + (SIndex % NCount) / TCount;
                int T = TBase + SIndex % TCount;
                output[o++] = L;
                output[o++] = V;
                space -= 2;
                if (T != TBase) {
                    output[o++] = T;
                    space --;
                }
                continue;
            }
            /* normalization changes */
            if (UCD_Check(self)) {
                Py_UCS4 value = ((PreviousDBVersion*)self)->normalization(code);
                if (value != 0) {
                    stack[stackptr++] = value;
                    continue;
                }
            }

            /* Other decompositions. */
            get_decomp_record(self, code, &index, &prefix, &count);

            /* Copy character if it is not decomposable, or has a
               compatibility decomposition, but we do NFD. */
            if (!count || (prefix && !k)) {
                output[o++] = code;
                space--;
                continue;
            }
            /* Copy decomposition onto the stack, in reverse
               order.  */
            while(count) {
                code = decomp_data[index + (--count)];
                stack[stackptr++] = code;
            }
        }
    }

    /* Sort each consecutive combining-character run canonically. */
    i = 0;
    while (i < o) {
        Py_ssize_t run_length, run_start;
        int needs_sort = 0;

        Py_UCS4 ch = output[i];
        prev = _getrecord_ex(ch)->combining;
        if (prev == 0) {
            i++;
            continue;
        }

        run_start = i++;
        while (i < o) {
            Py_UCS4 ch = output[i];
            cur = _getrecord_ex(ch)->combining;
            if (cur == 0) {
                break;
            }
            if (prev > cur) {
                needs_sort = 1;
            }
            prev = cur;
            i++;
        }
        if (!needs_sort) {
            continue;
        }

        run_length = i - run_start;
        if (run_length < CANONICAL_ORDERING_COUNTING_SORT_THRESHOLD) {
            canonical_ordering_sort_insertion(output + run_start, run_length);
            continue;
        }

        if (run_length > sortbuflen) {
            Py_UCS4 *new_sortbuf = sortbuf;
            PyMem_Resize(new_sortbuf, Py_UCS4, run_length);
            if (new_sortbuf == NULL) {
                PyErr_NoMemory();
                PyMem_Free(sortbuf);
                PyMem_Free(output);
                return NULL;
            }
            sortbuf = new_sortbuf;
            sortbuflen = run_length;
        }

        canonical_ordering_sort_counting(output + run_start, run_length,
                                         sortbuf);
    }
    PyMem_Free(sortbuf);
    result = PyUnicode_FromKindAndData(PyUnicode_4BYTE_KIND, output, o);
    PyMem_Free(output);
    return result;
}

static int
find_nfc_index(const struct reindex* nfc, Py_UCS4 code)
{
    /* The table is sorted by .start ascending with disjoint [start, start+count]
       ranges and ends with a sentinel whose .start exceeds every codepoint, so
       a single .start <= code test per entry also stops at the sentinel.  Find
       the first entry past code, then range-check the candidate (entry i - 1). */
    unsigned int i;
    for (i = 0; (Py_UCS4)nfc[i].start <= code; i++) {
    }
    if (i == 0) {
        return -1;
    }
    unsigned int start = nfc[i - 1].start;
    if (code <= start + nfc[i - 1].count) {
        return nfc[i - 1].index + (code - start);
    }
    return -1;
}

static PyObject*
nfc_nfkc(PyObject *self, PyObject *input, int k)
{
    PyObject *result;
    int kind;
    const void *data;
    Py_UCS4 *output;
    Py_ssize_t i, i1, o, len;
    int f,l,index,index1,comb;
    Py_UCS4 code;
    Py_ssize_t skipped[20];
    int cskipped = 0;

    result = nfd_nfkd(self, input, k);
    if (!result)
        return NULL;

    kind = PyUnicode_KIND(result);
    data = PyUnicode_DATA(result);
    len = PyUnicode_GET_LENGTH(result);

    /* We allocate a buffer for the output.
       If we find that we made no changes, we still return
       the NFD result. */
    output = PyMem_NEW(Py_UCS4, len);
    if (!output) {
        PyErr_NoMemory();
        Py_DECREF(result);
        return 0;
    }
    i = o = 0;

  again:
    while (i < len) {
      for (index = 0; index < cskipped; index++) {
          if (skipped[index] == i) {
              /* *i character is skipped.
                 Remove from list. */
              skipped[index] = skipped[cskipped-1];
              cskipped--;
              i++;
              goto again; /* continue while */
          }
      }
      /* Hangul Composition. We don't need to check for <LV,T>
         pairs, since we always have decomposed data. */
      code = PyUnicode_READ(kind, data, i);
      if (LBase <= code && code < (LBase+LCount) &&
          i + 1 < len &&
          VBase <= PyUnicode_READ(kind, data, i+1) &&
          PyUnicode_READ(kind, data, i+1) < (VBase+VCount)) {
          /* check L character is a modern leading consonant (0x1100 ~ 0x1112)
             and V character is a modern vowel (0x1161 ~ 0x1175). */
          int LIndex, VIndex;
          LIndex = code - LBase;
          VIndex = PyUnicode_READ(kind, data, i+1) - VBase;
          code = SBase + (LIndex*VCount+VIndex)*TCount;
          i+=2;
          if (i < len &&
              TBase < PyUnicode_READ(kind, data, i) &&
              PyUnicode_READ(kind, data, i) < (TBase+TCount)) {
              /* check T character is a modern trailing consonant
                 (0x11A8 ~ 0x11C2). */
              code += PyUnicode_READ(kind, data, i)-TBase;
              i++;
          }
          output[o++] = code;
          continue;
      }

      /* code is still input[i] here */
      f = find_nfc_index(nfc_first, code);
      if (f == -1) {
          output[o++] = code;
          i++;
          continue;
      }
      /* Find next unblocked character. */
      i1 = i+1;
      comb = 0;
      /* output base character for now; might be updated later. */
      output[o] = PyUnicode_READ(kind, data, i);
      while (i1 < len) {
          Py_UCS4 code1 = PyUnicode_READ(kind, data, i1);
          int comb1 = _getrecord_ex(code1)->combining;
          if (comb) {
              if (comb1 == 0)
                  break;
              if (comb >= comb1) {
                  /* Character is blocked. */
                  i1++;
                  continue;
              }
          }
          l = find_nfc_index(nfc_last, code1);
          /* i1 cannot be combined with i. If i1
             is a starter, we don't need to look further.
             Otherwise, record the combining class. */
          if (l == -1) {
            not_combinable:
              if (comb1 == 0)
                  break;
              comb = comb1;
              i1++;
              continue;
          }
          index = f*TOTAL_LAST + l;
          index1 = comp_index[index >> COMP_SHIFT];
          code = comp_data[(index1<<COMP_SHIFT)+
                           (index&((1<<COMP_SHIFT)-1))];
          if (code == 0)
              goto not_combinable;

          /* Replace the original character. */
          output[o] = code;
          /* Mark the second character unused. */
          assert(cskipped < 20);
          skipped[cskipped++] = i1;
          i1++;
          f = find_nfc_index(nfc_first, output[o]);
          if (f == -1)
              break;
      }
      /* Output character was already written.
         Just advance the indices. */
      o++; i++;
    }
    if (o == len) {
        /* No changes. Return original string. */
        PyMem_Free(output);
        return result;
    }
    Py_DECREF(result);
    result = PyUnicode_FromKindAndData(PyUnicode_4BYTE_KIND,
                                       output, o);
    PyMem_Free(output);
    return result;
}

// This needs to match the logic in makeunicodedata.py
// which constructs the quickcheck data.
typedef enum {YES = 0, MAYBE = 1, NO = 2} QuickcheckResult;

/* Run the Unicode normalization "quickcheck" algorithm.
 *
 * Return YES or NO if quickcheck determines the input is certainly
 * normalized or certainly not, and MAYBE if quickcheck is unable to
 * tell.
 *
 * If `yes_only` is true, then return MAYBE as soon as we determine
 * the answer is not YES.
 *
 * For background and details on the algorithm, see UAX #15:
 *   https://www.unicode.org/reports/tr15/#Detecting_Normalization_Forms
 */
static QuickcheckResult
is_normalized_quickcheck(PyObject *self, PyObject *input, bool nfc, bool k, 
                         bool yes_only)
{
    /* UCD 3.2.0 is requested, quickchecks must be disabled. */
    if (UCD_Check(self)) {
        return MAYBE;
    }

    if (PyUnicode_IS_ASCII(input)) {
        return YES;
    }

    Py_ssize_t i, len;
    int kind;
    const void *data;
    unsigned char prev_combining = 0;

    /* The two quickcheck bits at this shift have type QuickcheckResult. */
    int quickcheck_shift = (nfc ? 4 : 0) + (k ? 2 : 0);

    QuickcheckResult result = YES; /* certainly normalized, unless we find something */

    i = 0;
    kind = PyUnicode_KIND(input);
    data = PyUnicode_DATA(input);
    len = PyUnicode_GET_LENGTH(input);
    while (i < len) {
        Py_UCS4 ch = PyUnicode_READ(kind, data, i++);
        const _PyUnicodePlus_DatabaseRecord *record = _getrecord_ex(ch);

        unsigned char combining = record->combining;
        if (combining && prev_combining > combining)
            return NO; /* non-canonical sort order, not normalized */
        prev_combining = combining;

        unsigned char quickcheck_whole = record->normalization_quick_check;
        if (yes_only) {
            if (quickcheck_whole & (3 << quickcheck_shift))
                return MAYBE;
        } else {
            switch ((quickcheck_whole >> quickcheck_shift) & 3) {
            case NO:
              return NO;
            case MAYBE:
              result = MAYBE; /* this string might need normalization */
            }
        }
    }
    return result;
}

/*[clinic input]
unicodedata.UCD.is_normalized

    self: self
    form: unicode
    unistr as input: unicode
    /

Return whether the Unicode string unistr is in the normal form 'form'.

Valid values for form are 'NFC', 'NFKC', 'NFD', and 'NFKD'.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_normalized_impl(PyObject *self, PyObject *form,
                                   PyObject *input)
/*[clinic end generated code: output=11e5a3694e723ca5 input=a544f14cea79e508]*/
{
    if (PyUnicode_GET_LENGTH(input) == 0) {
        /* special case empty input strings. */
        Py_RETURN_TRUE;
    }

    PyObject *result;
    bool nfc = false;
    bool k = false;
    QuickcheckResult m;

    PyObject *cmp;
    int match = 0;

    if (PyUnicode_CompareWithASCIIString(form, "NFC") == 0) {
        nfc = true;
    }
    else if (PyUnicode_CompareWithASCIIString(form, "NFKC") == 0) {
        nfc = true;
        k = true;
    }
    else if (PyUnicode_CompareWithASCIIString(form, "NFD") == 0) {
        /* matches default values for `nfc` and `k` */
    }
    else if (PyUnicode_CompareWithASCIIString(form, "NFKD") == 0) {
        k = true;
    }
    else {
        PyErr_SetString(PyExc_ValueError, "invalid normalization form");
        return NULL;
    }

    m = is_normalized_quickcheck(self, input, nfc, k, false);

    if (m == MAYBE) {
        cmp = (nfc ? nfc_nfkc : nfd_nfkd)(self, input, k);
        if (cmp == NULL) {
            return NULL;
        }
        match = PyUnicode_Compare(input, cmp);
        Py_DECREF(cmp);
        result = (match == 0) ? Py_True : Py_False;
    }
    else {
        result = (m == YES) ? Py_True : Py_False;
    }

    return Py_NewRef(result);
}


/*[clinic input]
unicodedata.UCD.normalize

    self: self
    form: unicode
    unistr as input: unicode
    /

Return the normal form 'form' for the Unicode string unistr.

Valid values for form are 'NFC', 'NFKC', 'NFD', and 'NFKD'.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_normalize_impl(PyObject *self, PyObject *form,
                               PyObject *input)
/*[clinic end generated code: output=05ca4385a2ad6983 input=3a5206c0ad2833fb]*/
{
    if (PyUnicode_GET_LENGTH(input) == 0) {
        /* Special case empty input strings, since resizing
           them  later would cause internal errors. */
        return PyUnicode_FromObject(input);
    }

    if (PyUnicode_CompareWithASCIIString(form, "NFC") == 0) {
        if (is_normalized_quickcheck(self, input,
                                     true,  false, true) == YES) {
            return PyUnicode_FromObject(input);
        }
        return nfc_nfkc(self, input, 0);
    }
    if (PyUnicode_CompareWithASCIIString(form, "NFKC") == 0) {
        if (is_normalized_quickcheck(self, input,
                                     true,  true,  true) == YES) {
            return PyUnicode_FromObject(input);
        }
        return nfc_nfkc(self, input, 1);
    }
    if (PyUnicode_CompareWithASCIIString(form, "NFD") == 0) {
        if (is_normalized_quickcheck(self, input,
                                     false, false, true) == YES) {
            return PyUnicode_FromObject(input);
        }
        return nfd_nfkd(self, input, 0);
    }
    if (PyUnicode_CompareWithASCIIString(form, "NFKD") == 0) {
        if (is_normalized_quickcheck(self, input,
                                     false, true,  true) == YES) {
            return PyUnicode_FromObject(input);
        }
        return nfd_nfkd(self, input, 1);
    }
    PyErr_SetString(PyExc_ValueError, "invalid normalization form");
    return NULL;
}

/* -------------------------------------------------------------------- */
/* unicode character name tables */

/* data file generated by Tools/unicode/makeunicodedata.py */
#include "unicodename_db.h"

/* -------------------------------------------------------------------- */
/* database code (cut and pasted from the unidb package) */

static const char * const hangul_syllables[][3] = {
    { "G",  "A",   ""   },
    { "GG", "AE",  "G"  },
    { "N",  "YA",  "GG" },
    { "D",  "YAE", "GS" },
    { "DD", "EO",  "N", },
    { "R",  "E",   "NJ" },
    { "M",  "YEO", "NH" },
    { "B",  "YE",  "D"  },
    { "BB", "O",   "L"  },
    { "S",  "WA",  "LG" },
    { "SS", "WAE", "LM" },
    { "",   "OE",  "LB" },
    { "J",  "YO",  "LS" },
    { "JJ", "U",   "LT" },
    { "C",  "WEO", "LP" },
    { "K",  "WE",  "LH" },
    { "T",  "WI",  "M"  },
    { "P",  "YU",  "B"  },
    { "H",  "EU",  "BS" },
    { 0,    "YI",  "S"  },
    { 0,    "I",   "SS" },
    { 0,    0,     "NG" },
    { 0,    0,     "J"  },
    { 0,    0,     "C"  },
    { 0,    0,     "K"  },
    { 0,    0,     "T"  },
    { 0,    0,     "P"  },
    { 0,    0,     "H"  }
};

static int
find_prefix_id(Py_UCS4 code)
{
    for (int i = 0; i < (int)Py_ARRAY_LENGTH(derived_name_ranges); i++) {
        if (code < derived_name_ranges[i].first) {
            return -1;
        }
        if (code <= derived_name_ranges[i].last) {
            return derived_name_ranges[i].prefixid;
        }
    }
    return -1;
}

/* macros used to determine if the given code point is in the PUA range that
 * we are using to store aliases and named sequences */
#define IS_ALIAS(cp) ((cp >= aliases_start) && (cp < aliases_end))
#define IS_NAMED_SEQ(cp) ((cp >= named_sequences_start) && \
                          (cp < named_sequences_end))


// DAWG decoding functions

static unsigned int
_dawg_decode_varint_unsigned(unsigned int index, unsigned int* result)
{
    unsigned int res = 0;
    unsigned int shift = 0;
    for (;;) {
        unsigned char byte = packed_name_dawg[index];
        res |= (byte & 0x7f) << shift;
        index++;
        shift += 7;
        if (!(byte & 0x80)) {
            *result = res;
            return index;
        }
    }
}

static int
_dawg_match_edge(const char* name, unsigned int namelen, unsigned int size,
                 unsigned int label_offset, unsigned int namepos)
{
    // This returns 1 if the edge matched, 0 if it didn't (but further edges
    // could match) and -1 if the name cannot match at all.
    if (size > 1 && namepos + size > namelen) {
        return 0;
    }
    for (unsigned int i = 0; i < size; i++) {
        if (packed_name_dawg[label_offset + i] != Py_TOUPPER(name[namepos + i])) {
            if (i > 0) {
                return -1; // cannot match at all
            }
            return 0;
        }
    }
    return 1;
}

// reading DAWG node information:
// a node is encoded by a varint. The lowest bit of that int is set if the node
// is a final, accepting state. The higher bits of that int represent the
// number of names that are encoded by the sub-DAWG started by this node. It's
// used to compute the position of a name.
//
// the starting node of the DAWG is at position 0.
//
// the varint representing a node is followed by the node's edges, the encoding
// is described below


static unsigned int
_dawg_decode_node(unsigned int node_offset, bool* final)
{
    unsigned int num;
    node_offset = _dawg_decode_varint_unsigned(node_offset, &num);
    *final = num & 1;
    return node_offset;
}

static bool
_dawg_node_is_final(unsigned int node_offset)
{
    unsigned int num;
    _dawg_decode_varint_unsigned(node_offset, &num);
    return num & 1;
}

static unsigned int
_dawg_node_descendant_count(unsigned int node_offset)
{
    unsigned int num;
    _dawg_decode_varint_unsigned(node_offset, &num);
    return num >> 1;
}


// reading DAWG edge information:
// a DAWG edge is comprised of the following information:
// (1) the size of the label of the string attached to the edge
// (2) the characters of that edge
// (3) the target node
// (4) whether the edge is the last edge in the list of edges following a node
//
// this information is encoded in a compact form as follows:
//
// +---------+-----------------+--------------+--------------------
// |  varint | size (if != 1)  | label chars  | ... next edge ...
// +---------+-----------------+--------------+--------------------
//
// - first comes a varint
//     - the lowest bit of that varint is whether the edge is final (4)
//     - the second lowest bit of that varint is true if the size of
//       the length of the label is 1 (1)
//     - the rest of the varint is an offset that can be used to compute
//       the offset of the target node of that edge (3)
//  - if the size is not 1, the first varint is followed by a
//    character encoding the number of characters of the label (1)
//    (unicode character names aren't larger than 256 bytes, therefore each
//    edge label can be at most 256 chars, but is usually smaller)
//  - the next size bytes are the characters of the label (2)
//
// the offset of the target node is computed as follows: the number in the
// upper bits of the varint needs to be added to the offset of the target node
// of the previous edge. For the first edge, where there is no previous target
// node, the offset of the first edge is used.
// The intuition here is that edges going out from a node often lead to nodes
// that are close by, leading to small offsets from the current node and thus
// fewer bytes.
//
// There is a special case: if a final node has no outgoing edges, it has to be
// followed by a 0 byte to indicate that there are no edges (because the end of
// the edge list is normally indicated in a bit in the edge encoding). This is
// indicated by _dawg_decode_edge returning -1


static int
_dawg_decode_edge(bool is_first_edge, unsigned int prev_target_node_offset,
                  unsigned int edge_offset, unsigned int* size,
                  unsigned int* label_offset, unsigned int* target_node_offset)
{
    unsigned int num;
    edge_offset = _dawg_decode_varint_unsigned(edge_offset, &num);
    if (num == 0 && is_first_edge) {
        return -1; // trying to decode past a final node without outgoing edges
    }
    bool last_edge = num & 1;
    num >>= 1;
    bool len_is_one = num & 1;
    num >>= 1;
    *target_node_offset = prev_target_node_offset + num;
    if (len_is_one) {
        *size = 1;
    } else {
        *size = packed_name_dawg[edge_offset++];
    }
    *label_offset = edge_offset;
    return last_edge;
}

static int
_lookup_dawg_packed(const char* name, unsigned int namelen)
{
    unsigned int stringpos = 0;
    unsigned int node_offset = 0;
    unsigned int result = 0; // this is the number of final nodes that we skipped to match name
    while (stringpos < namelen) {
        bool final;
        unsigned int edge_offset = _dawg_decode_node(node_offset, &final);
        unsigned int prev_target_node_offset = edge_offset;
        bool is_first_edge = true;
        for (;;) {
            unsigned int size;
            unsigned int label_offset, target_node_offset;
            int last_edge = _dawg_decode_edge(
                    is_first_edge, prev_target_node_offset, edge_offset,
                    &size, &label_offset, &target_node_offset);
            if (last_edge == -1) {
                return -1;
            }
            is_first_edge = false;
            prev_target_node_offset = target_node_offset;
            int matched = _dawg_match_edge(name, namelen, size, label_offset, stringpos);
            if (matched == -1) {
                return -1;
            }
            if (matched) {
                if (final)
                    result += 1;
                stringpos += size;
                node_offset = target_node_offset;
                break;
            }
            if (last_edge) {
                return -1;
            }
            result += _dawg_node_descendant_count(target_node_offset);
            edge_offset = label_offset + size;
        }
    }
    if (_dawg_node_is_final(node_offset)) {
        return result;
    }
    return -1;
}

static int
_inverse_dawg_lookup(char* buffer, unsigned int buflen, unsigned int pos)
{
    unsigned int node_offset = 0;
    unsigned int bufpos = 0;
    for (;;) {
        bool final;
        unsigned int edge_offset = _dawg_decode_node(node_offset, &final);

        if (final) {
            if (pos == 0) {
                if (bufpos + 1 == buflen) {
                    return 0;
                }
                buffer[bufpos] = '\0';
                return 1;
            }
            pos--;
        }
        unsigned int prev_target_node_offset = edge_offset;
        bool is_first_edge = true;
        for (;;) {
            unsigned int size;
            unsigned int label_offset, target_node_offset;
            int last_edge = _dawg_decode_edge(
                    is_first_edge, prev_target_node_offset, edge_offset,
                    &size, &label_offset, &target_node_offset);
            if (last_edge == -1) {
                return 0;
            }
            is_first_edge = false;
            prev_target_node_offset = target_node_offset;

            unsigned int descendant_count = _dawg_node_descendant_count(target_node_offset);
            if (pos < descendant_count) {
                if (bufpos + size >= buflen) {
                    return 0; // buffer overflow
                }
                for (unsigned int i = 0; i < size; i++) {
                    buffer[bufpos++] = packed_name_dawg[label_offset++];
                }
                node_offset = target_node_offset;
                break;
            } else if (!last_edge) {
                pos -= descendant_count;
                edge_offset = label_offset + size;
            } else {
                return 0;
            }
        }
    }
}


static int
_getucname(PyObject *self,
           Py_UCS4 code, char* buffer, int buflen, int with_alias_and_seq)
{
    /* Find the name associated with the given code point.
     * If with_alias_and_seq is 1, check for names in the Private Use Area 15
     * that we are using for aliases and named sequences. */
    int offset;

    if (code >= 0x110000)
        return 0;

    /* XXX should we just skip all the code points in the PUAs here? */
    if (!with_alias_and_seq && (IS_ALIAS(code) || IS_NAMED_SEQ(code)))
        return 0;

    if (UCD_Check(self)) {
        /* in 3.2.0 there are no aliases and named sequences */
        const change_record *old;
        if (IS_ALIAS(code) || IS_NAMED_SEQ(code))
            return 0;
        old = get_old_record(self, code);
        if (old->category_changed == 0) {
            /* unassigned */
            return 0;
        }
    }

    int prefixid = find_prefix_id(code);
    if (prefixid == 0) {
        assert(SBase <= code && code < SBase+SCount);
        /* Hangul syllable. */
        int SIndex = code - SBase;
        int L = SIndex / NCount;
        int V = (SIndex % NCount) / TCount;
        int T = SIndex % TCount;

        if (buflen < 27)
            /* Worst case: HANGUL SYLLABLE <10chars>. */
            return 0;
        strcpy(buffer, "HANGUL SYLLABLE ");
        buffer += 16;
        strcpy(buffer, hangul_syllables[L][0]);
        buffer += strlen(hangul_syllables[L][0]);
        strcpy(buffer, hangul_syllables[V][1]);
        buffer += strlen(hangul_syllables[V][1]);
        strcpy(buffer, hangul_syllables[T][2]);
        buffer += strlen(hangul_syllables[T][2]);
        *buffer = '\0';
        return 1;
    }

    if (prefixid > 0) {
        const char *prefix = derived_name_prefixes[prefixid];
        if (snprintf(buffer, buflen, "%s%04X", prefix, code) >= buflen) {
            return 0;
        }
        return 1;
    }

    /* get position of codepoint in order of names in the dawg */
    offset = dawg_codepoint_to_pos_index1[(code>>DAWG_CODEPOINT_TO_POS_SHIFT)];
    offset = dawg_codepoint_to_pos_index2[(offset<<DAWG_CODEPOINT_TO_POS_SHIFT) +
                               (code&((1<<DAWG_CODEPOINT_TO_POS_SHIFT)-1))];
    if (offset == DAWG_CODEPOINT_TO_POS_NOTFOUND)
        return 0;

    assert(buflen >= 0);
    return _inverse_dawg_lookup(buffer, Py_SAFE_DOWNCAST(buflen, int, unsigned int), offset);
}

static int
capi_getucname(Py_UCS4 code,
               char* buffer, int buflen,
               int with_alias_and_seq)
{
    return _getucname(NULL, code, buffer, buflen, with_alias_and_seq);

}

static void
find_syllable(const char *str, int remaining, int *len, int *pos, int count, int column)
{
    int i, len1;
    *len = -1;
    for (i = 0; i < count; i++) {
        const char *s = hangul_syllables[i][column];
        len1 = Py_SAFE_DOWNCAST(strlen(s), size_t, int);
        if (len1 <= *len)
            continue;
        if (len1 <= remaining && PyOS_strnicmp(str, s, len1) == 0) {
            *len = len1;
            *pos = i;
        }
    }
    if (*len == -1) {
        *len = 0;
    }
}

static int
_check_alias_and_seq(Py_UCS4* code, int with_named_seq)
{
    /* check if named sequences are allowed */
    if (!with_named_seq && IS_NAMED_SEQ(*code))
        return 0;
    /* if the code point is in the PUA range that we use for aliases,
     * convert it to obtain the right code point */
    if (IS_ALIAS(*code))
        *code = name_aliases[*code-aliases_start];
    return 1;
}

static Py_UCS4
parse_hex_code(const char *name, int namelen)
{
    if (namelen < 4 || namelen > 6) {
        return (Py_UCS4)-1;
    }
    if (*name == '0') {
        return (Py_UCS4)-1;
    }
    int v = 0;
    while (namelen--) {
        v *= 16;
        Py_UCS1 c = Py_TOUPPER(*name);
        if (c >= '0' && c <= '9') {
            v += c - '0';
        }
        else if (c >= 'A' && c <= 'F') {
            v += c - 'A' + 10;
        }
        else {
            return (Py_UCS4)-1;
        }
        name++;
    }
    if (v > 0x10ffff) {
        return (Py_UCS4)-1;
    }
    return v;
}

static int
_getcode(const char* name, int namelen, Py_UCS4* code)
{
    /* Return the code point associated with the given name.
     * Named aliases are not resolved, they are returned as a code point in the
     * PUA */

    if (namelen < 0) {
        return 0;
    }
    int i = 0;
    size_t prefixlen;
    for (; i < (int)Py_ARRAY_LENGTH(derived_name_prefixes); i++) {
        const char *prefix = derived_name_prefixes[i];
        prefixlen = strlen(derived_name_prefixes[i]);
        if (prefixlen <= (size_t)namelen && PyOS_strnicmp(name, prefix, prefixlen) == 0) {
            break;
        }
    }

    if (i == 0) {
        /* Hangul syllables. */
        assert(PyOS_strnicmp(name, "HANGUL SYLLABLE ", 16) == 0);
        int len, L = -1, V = -1, T = -1;
        const char *pos = name + 16;
        find_syllable(pos, namelen - (int)(pos - name), &len, &L, LCount, 0);
        pos += len;
        find_syllable(pos, namelen - (int)(pos - name), &len, &V, VCount, 1);
        pos += len;
        find_syllable(pos, namelen - (int)(pos - name), &len, &T, TCount, 2);
        pos += len;
        if (L != -1 && V != -1 && T != -1 && pos-name == namelen) {
            *code = SBase + (L*VCount+V)*TCount + T;
            return 1;
        }
        /* Otherwise, it's an illegal syllable name. */
        return 0;
    }

    if (i < (int)Py_ARRAY_LENGTH(derived_name_prefixes)) {
        Py_UCS4 v = parse_hex_code(name + prefixlen, namelen - (int)prefixlen);
        if (find_prefix_id(v) != i) {
            return 0;
        }
        *code = v;
        return 1;
    }

    int position = _lookup_dawg_packed(name, Py_SAFE_DOWNCAST(namelen, int, unsigned int));
    if (position < 0) {
        return 0;
    }
    *code = dawg_pos_to_codepoint[position];
    return 1;
}


static int
capi_getcode(const char* name, int namelen, Py_UCS4* code,
             int with_named_seq)
{
    if (!_getcode(name, namelen, code)) {
        return 0;
    }
    return _check_alias_and_seq(code, with_named_seq);
}

static PyObject *
unicodedata_create_capi(void)
{
    // Statically allocated so that any cached pointers stay valid after unicodedata
    // is removed from sys.modules and the capsule is gc'd (gh-149449).
    static _PyUnicode_Name_CAPI capi = {
        .getname = capi_getucname,
        .getcode = capi_getcode,
    };
    return PyCapsule_New(&capi, PyUnicodeData_CAPSULE_NAME, NULL);
}


/* -------------------------------------------------------------------- */
/* Python bindings */

/*[clinic input]
unicodedata.UCD.name

    self: self
    chr: int(accept={str})
    default: object=NULL
    /

Returns the name assigned to the character chr as a string.

If no name is defined, default is returned, or, if not given,
ValueError is raised.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_name_impl(PyObject *self, int chr, PyObject *default_value)
/*[clinic end generated code: output=6bbb37a326407707 input=3e0367f534de56d9]*/
{
    char name[NAME_MAXLEN+1];
    Py_UCS4 c = (Py_UCS4)chr;

    if (!_getucname(self, c, name, NAME_MAXLEN, 0)) {
        if (default_value == NULL) {
            PyErr_SetString(PyExc_ValueError, "no such name");
            return NULL;
        }
        else {
            return Py_NewRef(default_value);
        }
    }

    return PyUnicode_FromString(name);
}

/*[clinic input]
unicodedata.isxidstart

    chr: int(accept={str})
    /

Return True if the character has the XID_Start property, else False.

[clinic start generated code]*/

static PyObject *
unicodedata_isxidstart_impl(PyObject *module, int chr)
/*[clinic end generated code: output=7ae0e1a3915aa031 input=3812717f3a6bfc56]*/
{
    return PyBool_FromLong(_PyUnicodePlus_IsXidStart(chr));
}

/*[clinic input]
unicodedata.isxidcontinue

    chr: int(accept={str})
    /

Return True if the character has the XID_Continue property, else False.

[clinic start generated code]*/

static PyObject *
unicodedata_isxidcontinue_impl(PyObject *module, int chr)
/*[clinic end generated code: output=517caa8b38c73aed input=a971ed6e57cac374]*/
{
    return PyBool_FromLong(_PyUnicodePlus_IsXidContinue(chr));
}

/*[clinic input]
unicodedata.UCD.lookup

    self: self
    name: str(accept={str, robuffer}, zeroes=True)
    /

Look up character by name.

If a character with the given name is found, return the
corresponding character.  If not found, KeyError is raised.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_lookup_impl(PyObject *self, const char *name,
                            Py_ssize_t name_length)
/*[clinic end generated code: output=7f03fc4959b242f6 input=a557be0f8607a0d6]*/
{
    Py_UCS4 code;
    unsigned int index;
    if (name_length > NAME_MAXLEN) {
        PyErr_SetString(PyExc_KeyError, "name too long");
        return NULL;
    }

    if (!_getcode(name, (int)name_length, &code)) {
        PyErr_Format(PyExc_KeyError, "undefined character name '%s'", name);
        return NULL;
    }
    if (UCD_Check(self)) {
        /* in 3.2.0 there are no aliases and named sequences */
        if (IS_ALIAS(code) || IS_NAMED_SEQ(code)) {
            PyErr_Format(PyExc_KeyError, "undefined character name '%s'", name);
            return 0;
        }
    }
    /* check if code is in the PUA range that we use for named sequences
       and convert it */
    if (IS_NAMED_SEQ(code)) {
        index = code-named_sequences_start;
        return PyUnicode_FromKindAndData(PyUnicode_2BYTE_KIND,
                                         named_sequences[index].seq,
                                         named_sequences[index].seqlen);
    }
    if (IS_ALIAS(code)) {
        code = name_aliases[code-aliases_start];
    }
    return PyUnicode_FromOrdinal(code);
}


/* Grapheme Cluster Break algorithm */

enum ExtPictState {
    ExtPictState_Init,
    // \p{Extended_Pictographic} Extend*
    ExtPictState_Started,
    // ... ZWJ
    ExtPictState_ZWJ,
    // ... \p{Extended_Pictographic}
    ExtPictState_Matched,
};

enum InCBState {
    InCBState_Init,
    // \p{InCB=Linker} \p{InCB=Extend}*
    InCBState_Linker,
    // ... \p{InCB=Consonant}
    InCBState_Matched,
};

typedef struct {
    PyObject *str;
    Py_ssize_t start;
    Py_ssize_t pos;
    Py_ssize_t end;
    int gcb;
    enum ExtPictState ep_state;
    enum InCBState incb_state;
    bool ri_flag;
} _PyGraphemeBreak;

static inline enum ExtPictState
update_ext_pict_state(enum ExtPictState state, int gcb, bool ext_pict)
{
    if (ext_pict) {
        return (state == ExtPictState_ZWJ) ? ExtPictState_Matched : ExtPictState_Started;
    }
    if (state == ExtPictState_Started || state == ExtPictState_Matched) {
        if (gcb == GCB_Extend) {
            return ExtPictState_Started;
        }
        if (gcb == GCB_ZWJ) {
            return ExtPictState_ZWJ;
        }
    }
    return ExtPictState_Init;
}

static inline enum InCBState
update_incb_state(enum InCBState state, int incb)
{
    if (incb == InCB_Linker) {
        return InCBState_Linker;
    }
    if (state == InCBState_Linker) {
        if (incb == InCB_Extend) {
            return InCBState_Linker;
        }
        if (incb == InCB_Consonant) {
            return InCBState_Matched;
        }
    }
    return InCBState_Init;
}

static inline bool
update_ri_flag(bool flag, int gcb)
{
    if (gcb == GCB_Regional_Indicator) {
        return !flag;
    }
    else {
        return false;
    }
}

static inline bool
grapheme_break(int prev_gcb, int curr_gcb, enum ExtPictState ep_state,
               bool ri_flag, enum InCBState incb_state)
{
    /* GB3 */
    if (prev_gcb == GCB_CR && curr_gcb == GCB_LF) {
        return false;
    }

    /* GB4 */
    if (prev_gcb == GCB_CR ||
        prev_gcb == GCB_LF ||
        prev_gcb == GCB_Control)
    {
        return true;
    }

    /* GB5 */
    if (curr_gcb == GCB_CR ||
        curr_gcb == GCB_LF ||
        curr_gcb == GCB_Control)
    {
        return true;
    }

    /* GB6 */
    if (prev_gcb == GCB_L &&
        (curr_gcb == GCB_L ||
         curr_gcb == GCB_V ||
         curr_gcb == GCB_LV ||
         curr_gcb == GCB_LVT))
    {
        return false;
    }

    /* GB7 */
    if ((prev_gcb == GCB_LV || prev_gcb == GCB_V) &&
        (curr_gcb == GCB_V || curr_gcb == GCB_T))
    {
        return false;
    }

    /* GB8 */
    if ((prev_gcb == GCB_LVT || prev_gcb == GCB_T) &&
        curr_gcb == GCB_T)
    {
        return false;
    }

    /* GB9 */
    if (curr_gcb == GCB_Extend || curr_gcb == GCB_ZWJ) {
        return false;
    }

    /* GB9a */
    if (curr_gcb == GCB_SpacingMark) {
        return false;
    }

    /* GB9b */
    if (prev_gcb == GCB_Prepend) {
        return false;
    }

    /* GB9c */
    if (incb_state == InCBState_Matched) {
        return false;
    }

    /* GB11 */
    if (ep_state == ExtPictState_Matched) {
        return false;
    }

    /* GB12 and GB13 */
    if (prev_gcb == GCB_Regional_Indicator && curr_gcb == prev_gcb) {
        return ri_flag;
    }

    /* GB999 */
    return true;
}

static void
_Py_InitGraphemeBreak(_PyGraphemeBreak *iter, PyObject *str,
                      Py_ssize_t start, Py_ssize_t end)
{
    iter->str = str;
    iter->start = iter->pos = start;
    iter->end = end;
    iter->gcb = 0;
    iter->ep_state = ExtPictState_Init;
    iter->ri_flag = false;
    iter->incb_state = InCBState_Init;
}

static Py_ssize_t
_Py_NextGraphemeBreak(_PyGraphemeBreak *iter)
{
    if (iter->start >= iter->end) {
        return -1;
    }

    int kind = PyUnicode_KIND(iter->str);
    void *pstr = PyUnicode_DATA(iter->str);
    while (iter->pos < iter->end) {
        Py_UCS4 chr = PyUnicode_READ(kind, pstr, iter->pos);
        const _PyUnicodePlus_DatabaseRecord *record = _getrecord_ex(chr);
        int gcb = record->grapheme_cluster_break;
        iter->ep_state = update_ext_pict_state(iter->ep_state, gcb, record->ext_pict);
        iter->ri_flag = update_ri_flag(iter->ri_flag, gcb);
        iter->incb_state = update_incb_state(iter->incb_state, record->incb);
        int prev_gcb = iter->gcb;
        iter->gcb = gcb;
        if (iter->pos != iter->start &&
            grapheme_break(prev_gcb, gcb, iter->ep_state, iter->ri_flag,
                           iter->incb_state))
        {
            iter->start = iter->pos;
            return iter->pos++;
        }
        ++iter->pos;
    }
    iter->start = iter->pos;
    return iter->pos;
}


/* Text Segment object */

typedef struct {
    PyObject_HEAD
    PyObject *string;
    Py_ssize_t start;
    Py_ssize_t end;
} SegmentObject;

static void
Segment_dealloc(PyObject *self)
{
    PyTypeObject *tp = Py_TYPE(self);
    PyObject_GC_UnTrack(self);
    Py_DECREF(((SegmentObject *)self)->string);
    tp->tp_free(self);
    Py_DECREF(tp);
}

static int
Segment_traverse(PyObject *self, visitproc visit, void *arg)
{
    Py_VISIT(Py_TYPE(self));
    Py_VISIT(((SegmentObject *)self)->string);
    return 0;
}

static PyObject *
Segment_str(PyObject *self)
{
    SegmentObject *s = (SegmentObject *)self;
    return PyUnicode_Substring(s->string, s->start, s->end);
}

static PyObject *
Segment_repr(PyObject *self)
{
    SegmentObject *s = (SegmentObject *)self;
    return PyUnicode_FromFormat("<Segment %zd:%zd>", s->start, s->end);
}

static PyMemberDef Segment_members[] = {
    {"start", Py_T_PYSSIZET, offsetof(SegmentObject, start), Py_READONLY,
        PyDoc_STR("grapheme start")},
    {"end", Py_T_PYSSIZET, offsetof(SegmentObject, end), Py_READONLY,
        PyDoc_STR("grapheme end")},
    {NULL}  /* Sentinel */
};

static PyType_Slot Segment_slots[] = {
#ifdef PYPY_VERSION
    {Py_tp_new, disallow_instantiation},
#endif
    {Py_tp_dealloc, Segment_dealloc},
    {Py_tp_traverse, Segment_traverse},
    {Py_tp_str, Segment_str},
    {Py_tp_repr, Segment_repr},
    {Py_tp_members, Segment_members},
    {0, 0},
};

static PyType_Spec Segment_spec = {
    .name = "unicodedata.Segment",
    .basicsize = sizeof(SegmentObject),
    .flags = (
        Py_TPFLAGS_DEFAULT
        | Py_TPFLAGS_HAVE_GC
        | Py_TPFLAGS_DISALLOW_INSTANTIATION
        | Py_TPFLAGS_IMMUTABLETYPE
    ),
    .slots = Segment_slots
};


/* Grapheme Cluster iterator */

typedef struct {
    PyObject_HEAD
    _PyGraphemeBreak iter;
} GraphemeBreakIterator;

static void
GBI_dealloc(PyObject *self)
{
    PyTypeObject *tp = Py_TYPE(self);
    PyObject_GC_UnTrack(self);
    Py_DECREF(((GraphemeBreakIterator *)self)->iter.str);
    tp->tp_free(self);
    Py_DECREF(tp);
}

static int
GBI_traverse(PyObject *self, visitproc visit, void *arg)
{
    Py_VISIT(Py_TYPE(self));
    Py_VISIT(((GraphemeBreakIterator *)self)->iter.str);
    return 0;
}

static PyObject *
GBI_iternext(PyObject *self)
{
    GraphemeBreakIterator *it = (GraphemeBreakIterator *)self;
    Py_ssize_t start = it->iter.start;
    Py_ssize_t pos = _Py_NextGraphemeBreak(&it->iter);

    if (pos < 0) {
        return NULL;
    }
    PyObject *module = PyType_GetModule(Py_TYPE(it));
    PyObject *SegmentType = get_unicodedata_state(module)->SegmentType;
    SegmentObject *s = PyObject_GC_New(SegmentObject,
                                       (PyTypeObject *)SegmentType);
    if (!s) {
        return NULL;
    }
    s->string = Py_NewRef(it->iter.str);
    s->start = start;
    s->end = pos;
    PyObject_GC_Track(s);
    return (PyObject *)s;
}


static PyType_Slot GraphemeBreakIterator_slots[] = {
#ifdef PYPY_VERSION
    {Py_tp_new, disallow_instantiation},
#endif
    {Py_tp_dealloc, GBI_dealloc},
    {Py_tp_iter, PyObject_SelfIter},
    {Py_tp_iternext, GBI_iternext},
    {Py_tp_traverse, GBI_traverse},
    {0, 0},
};

static PyType_Spec GraphemeBreakIterator_spec = {
    .name = "unicodedata.GraphemeBreakIterator",
    .basicsize = sizeof(GraphemeBreakIterator),
    .flags = (
        Py_TPFLAGS_DEFAULT
        | Py_TPFLAGS_HAVE_GC
        | Py_TPFLAGS_DISALLOW_INSTANTIATION
        | Py_TPFLAGS_IMMUTABLETYPE
    ),
    .slots = GraphemeBreakIterator_slots
};


/*[clinic input]
unicodedata.iter_graphemes

    unistr: unicode
    start: Py_ssize_t = 0
    end: Py_ssize_t(c_default="PY_SSIZE_T_MAX") = sys.maxsize
    /

Returns an iterator to iterate over grapheme clusters.

It uses extended grapheme cluster rules from TR29.
[clinic start generated code]*/

static PyObject *
unicodedata_iter_graphemes_impl(PyObject *module, PyObject *unistr,
                                Py_ssize_t start, Py_ssize_t end)
/*[clinic end generated code: output=b0b831944265d36f input=a1454d9e8135951f]*/
{
#ifdef PYPY_VERSION
    /* A str subclass can refer back to the iterator or a segment. PyPy
       cannot collect this cycle across cpyext, so retain just the text. */
    unistr = PyUnicode_FromObject(unistr);
    if (unistr == NULL) {
        return NULL;
    }
#else
    Py_INCREF(unistr);
#endif
    PyObject *GraphemeBreakIteratorType = get_unicodedata_state(module)->GraphemeBreakIteratorType;
    GraphemeBreakIterator *gbi = PyObject_GC_New(GraphemeBreakIterator,
            (PyTypeObject *)GraphemeBreakIteratorType);
    if (!gbi) {
        Py_DECREF(unistr);
        return NULL;
    }

    Py_ssize_t len = PyUnicode_GET_LENGTH(unistr);
    ADJUST_INDICES(start, end, len);
    _Py_InitGraphemeBreak(&gbi->iter, unistr, start, end);
    PyObject_GC_Track(gbi);
    return (PyObject*)gbi;
}

/*[clinic input]
unicodedata.grapheme_cluster_break

    chr: int(accept={str})
    /

Returns the Grapheme_Cluster_Break property assigned to the character.
[clinic start generated code]*/

static PyObject *
unicodedata_grapheme_cluster_break_impl(PyObject *module, int chr)
/*[clinic end generated code: output=39542e0f63bba36f input=5da75e86435576fd]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    int index = (int) _getrecord_ex(c)->grapheme_cluster_break;
    return PyUnicode_FromString(_PyUnicode_GraphemeBreakNames[index]);
}

/*[clinic input]
unicodedata.indic_conjunct_break

    chr: int(accept={str})
    /

Returns the Indic_Conjunct_Break property assigned to the character.
[clinic start generated code]*/

static PyObject *
unicodedata_indic_conjunct_break_impl(PyObject *module, int chr)
/*[clinic end generated code: output=673eff2caf797f08 input=5c730f78e469f2e8]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    int index = (int) _getrecord_ex(c)->incb;
    return PyUnicode_FromString(_PyUnicode_IndicConjunctBreakNames[index]);
}

/*[clinic input]
@permit_long_summary
unicodedata.extended_pictographic

    chr: int(accept={str})
    /

Returns the Extended_Pictographic property assigned to the character, as boolean.
[clinic start generated code]*/

static PyObject *
unicodedata_extended_pictographic_impl(PyObject *module, int chr)
/*[clinic end generated code: output=b6bbb349427370b1 input=250d7bd988997eb3]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    int index = (int) _getrecord_ex(c)->ext_pict;
    return PyBool_FromLong(index);
}

/*[clinic input]
unicodedata.UCD.is_emoji

    self: self
    chr: int(accept={str})
    /

Returns True if chr is Emoji=Yes.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_emoji_impl(PyObject *self, int chr)
/*[clinic end generated code: output=c8198f08512ac46e input=b8cf9f213e8e44a5]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    if (_PyUnicodePlus_IsEmoji(c)) {
        Py_RETURN_TRUE;
    } else {
        Py_RETURN_FALSE;
    }
}

/*[clinic input]
unicodedata.UCD.is_emoji_presentation

    self: self
    chr: int(accept={str})
    /

Returns True if chr is Emoji_Presentation=Yes.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_emoji_presentation_impl(PyObject *self, int chr)
/*[clinic end generated code: output=c770f7a26779de70 input=f5d0f3e3f5133b0a]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    if (_PyUnicodePlus_IsEmojiPresentation(c)) {
        Py_RETURN_TRUE;
    } else {
        Py_RETURN_FALSE;
    }
}

/*[clinic input]
unicodedata.UCD.is_emoji_modifier

    self: self
    chr: int(accept={str})
    /

Returns True if chr is Emoji_Modifier=Yes.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_emoji_modifier_impl(PyObject *self, int chr)
/*[clinic end generated code: output=3c53d1032f4caa36 input=554f080907c42d32]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    if (_PyUnicodePlus_IsEmojiModifier(c)) {
        Py_RETURN_TRUE;
    } else {
        Py_RETURN_FALSE;
    }
}

/*[clinic input]
unicodedata.UCD.is_emoji_modifier_base

    self: self
    chr: int(accept={str})
    /

Returns True if chr is Emoji_Modifier_Base=Yes.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_emoji_modifier_base_impl(PyObject *self, int chr)
/*[clinic end generated code: output=b833341bb939eee4 input=f422772ff7f0b487]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    if (_PyUnicodePlus_IsEmojiModifierBase(c)) {
        Py_RETURN_TRUE;
    } else {
        Py_RETURN_FALSE;
    }
}

/*[clinic input]
unicodedata.UCD.is_emoji_component

    self: self
    chr: int(accept={str})
    /

Returns True if chr is Emoji_Component=Yes.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_emoji_component_impl(PyObject *self, int chr)
/*[clinic end generated code: output=b2563288f7cb2a5f input=57d8c229bf8f3878]*/
{
    Py_UCS4 c = (Py_UCS4)chr;
    if (_PyUnicodePlus_IsEmojiComponent(c)) {
        Py_RETURN_TRUE;
    } else {
        Py_RETURN_FALSE;
    }
}

/*[clinic input]
unicodedata.UCD.is_extended_pictographic

    self: self
    chr: int(accept={str})
    /

Alias for extended_pictographic(), for backward compatibility.
[clinic start generated code]*/

static PyObject *
unicodedata_UCD_is_extended_pictographic_impl(PyObject *self, int chr)
/*[clinic end generated code: output=ab92c472815421ac input=12fca184c5604436]*/
{
    return unicodedata_extended_pictographic_impl(self, chr);
}

/* The keys match the Python return types of the property functions. */
static PyObject *
property_value_key(const _PyUnicodePlus_PropertyValueAlias *record)
{
    if (strncmp(record->prop_ourname, "is_", 3) == 0) {
        return PyBool_FromLong(strcmp(record->value_shortname, "Y") == 0);
    }
    return PyUnicode_FromString(record->value_shortname);
}

static PyObject *
unicodedata_build_propval_aliases(void)
{
    PyObject *result = PyDict_New();
    if (!result)
        goto err;

    const char *current_prop = NULL, *current_value = NULL;
    PyObject *current_dict, *current_list;
    const _PyUnicodePlus_PropertyValueAlias *record = _PyUnicodePlus_PropertyValueAliases;
    for (; record->prop_ourname; record++) {
        if (!current_prop || 0 != strcmp(current_prop, record->prop_ourname)) {
            current_prop = record->prop_ourname;
            current_value = NULL;
            current_dict = PyDict_New();
            if (!current_dict)
                goto err;
            int rc = PyDict_SetItemString(result, current_prop, current_dict);
            Py_DECREF(current_dict);
            if (rc < 0)
                goto err;
        }

        if (!current_value || 0 != strcmp(current_value, record->value_shortname)) {
            current_value = record->value_shortname;
            current_list = PyList_New(0);
            if (!current_list)
                goto err;
            PyObject *key = property_value_key(record);
            if (!key) {
                Py_DECREF(current_list);
                goto err;
            }
            int rc = PyDict_SetItem(current_dict, key, current_list);
            Py_DECREF(key);
            Py_DECREF(current_list);
            if (rc < 0)
                goto err;
        }

        PyObject *alias = PyUnicode_FromString(record->value_alias);
        if (!alias)
            goto err;
        int rc = PyList_Append(current_list, alias);
        Py_DECREF(alias);
        if (rc < 0)
            goto err;
    }
    return result;

  err:
    Py_XDECREF(result);
    return NULL;
}

static PyObject *
unicodedata_build_propval_by_alias(void)
{
    PyObject *result = PyDict_New();
    if (!result)
        goto err;

    const char *current_prop = NULL;
    PyObject *current_dict;
    const _PyUnicodePlus_PropertyValueAlias *record = _PyUnicodePlus_PropertyValueAliases;
    for (; record->prop_ourname; record++) {
        if (!current_prop || 0 != strcmp(current_prop, record->prop_ourname)) {
            current_prop = record->prop_ourname;
            current_dict = PyDict_New();
            if (!current_dict)
                goto err;
            int rc = PyDict_SetItemString(result, current_prop, current_dict);
            Py_DECREF(current_dict);
            if (rc < 0)
                goto err;
        }

        PyObject *shortname = property_value_key(record);
        if (!shortname)
            goto err;
        int rc = PyDict_SetItemString(current_dict, record->value_alias, shortname);
        Py_DECREF(shortname);
        if (rc < 0)
            goto err;
    }
    return result;

  err:
    Py_XDECREF(result);
    return NULL;
}

/* Package-specific module functions are never exposed on the legacy UCD. */
/*[clinic input]
unicodedata.is_default_ignorable

    chr: int(accept={str})
    /

Return True if chr has the Default_Ignorable_Code_Point property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_default_ignorable_impl(PyObject *module, int chr)
/*[clinic end generated code: output=4ddf935569993bac input=34a0533b380c169e]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_DEFAULT_IGNORABLE_CODE_POINT);
}

/*[clinic input]
unicodedata.is_variation_selector

    chr: int(accept={str})
    /

Return True if chr has the Variation_Selector property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_variation_selector_impl(PyObject *module, int chr)
/*[clinic end generated code: output=c00f09542023640f input=1017d9ec0a65b748]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_VARIATION_SELECTOR);
}

/*[clinic input]
unicodedata.is_diacritic

    chr: int(accept={str})
    /

Return True if chr has the Diacritic property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_diacritic_impl(PyObject *module, int chr)
/*[clinic end generated code: output=e28e9ad7b7c95360 input=83024dce435bb95d]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_DIACRITIC);
}

/*[clinic input]
unicodedata.is_ideographic

    chr: int(accept={str})
    /

Return True if chr has the Ideographic property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_ideographic_impl(PyObject *module, int chr)
/*[clinic end generated code: output=8341145ce41712e6 input=6d3be9ccfee1f19d]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_IDEOGRAPHIC);
}

/*[clinic input]
unicodedata.is_unified_ideograph

    chr: int(accept={str})
    /

Return True if chr has the Unified_Ideograph property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_unified_ideograph_impl(PyObject *module, int chr)
/*[clinic end generated code: output=1eef7144f9a16b5a input=6fdb21b78ad54ea7]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_UNIFIED_IDEOGRAPH);
}

/*[clinic input]
unicodedata.is_noncharacter

    chr: int(accept={str})
    /

Return True if chr has the Noncharacter_Code_Point property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_noncharacter_impl(PyObject *module, int chr)
/*[clinic end generated code: output=fa24202a28bc848f input=f53ff57f34fcdb11]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_NONCHARACTER_CODE_POINT);
}

/*[clinic input]
unicodedata.is_bidi_control

    chr: int(accept={str})
    /

Return True if chr has the Bidi_Control property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_bidi_control_impl(PyObject *module, int chr)
/*[clinic end generated code: output=cc26db55b82f1a34 input=e11c289e575368b5]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_BIDI_CONTROL);
}

/*[clinic input]
unicodedata.is_join_control

    chr: int(accept={str})
    /

Return True if chr has the Join_Control property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_join_control_impl(PyObject *module, int chr)
/*[clinic end generated code: output=c0c541610c1e3743 input=842d8b403d930bdc]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_JOIN_CONTROL);
}

/*[clinic input]
unicodedata.is_white_space

    chr: int(accept={str})
    /

Return True if chr has the White_Space property.
[clinic start generated code]*/

static PyObject *
unicodedata_is_white_space_impl(PyObject *module, int chr)
/*[clinic end generated code: output=3a375146472bfcbb input=b1b113127e9baeb3]*/
{
    return PyBool_FromLong(get_binary_flags(chr) & UDP_WHITE_SPACE);
}

/*[clinic input]
unicodedata.joining_type

    chr: int(accept={str})
    /

Return the Unicode Joining_Type property of chr.
[clinic start generated code]*/

static PyObject *
unicodedata_joining_type_impl(PyObject *module, int chr)
/*[clinic end generated code: output=8ff6265a2eb1755e input=45849d707a0b84d8]*/
{
    return PyUnicode_FromString(joining_type_names[get_joining_type(chr)]);
}

/*[clinic input]
unicodedata.joining_group

    chr: int(accept={str})
    /

Return the Unicode Joining_Group property of chr.
[clinic start generated code]*/

static PyObject *
unicodedata_joining_group_impl(PyObject *module, int chr)
/*[clinic end generated code: output=d873758fdb356f9d input=c07e55f9bbbfeda2]*/
{
    return PyUnicode_FromString(joining_group_names[get_joining_group(chr)]);
}

/*[clinic input]
unicodedata.bidi_paired_bracket

    chr: int(accept={str})
    /

Return the Unicode paired bracket of chr, or None if absent.
[clinic start generated code]*/

static PyObject *
unicodedata_bidi_paired_bracket_impl(PyObject *module, int chr)
/*[clinic end generated code: output=ae5bdd30a7863a4b input=c9660ec0ac30e870]*/
{
    Py_UCS4 partner = get_paired_bracket(chr);
    if (!partner) {
        Py_RETURN_NONE;
    }
    return PyUnicode_FromOrdinal(partner);
}

/*[clinic input]
unicodedata.bidi_paired_bracket_type

    chr: int(accept={str})
    /

Return the bracket type of chr as Open, Close or None (a string).
[clinic start generated code]*/

static PyObject *
unicodedata_bidi_paired_bracket_type_impl(PyObject *module, int chr)
/*[clinic end generated code: output=cdc378e2a0f3f601 input=659b8a0cb3380dbb]*/
{
    return PyUnicode_FromString(bracket_type_names[get_bracket_type(chr)]);
}

/*[clinic input]
unicodedata.bidi_mirroring_glyph

    chr: int(accept={str})
    /

Return the Unicode mirroring glyph of chr, or None if absent.
[clinic start generated code]*/

static PyObject *
unicodedata_bidi_mirroring_glyph_impl(PyObject *module, int chr)
/*[clinic end generated code: output=777d188e72672df7 input=714916d61eb8e6fe]*/
{
    Py_UCS4 mirror = get_mirroring_glyph(chr);
    if (!mirror) {
        Py_RETURN_NONE;
    }
    return PyUnicode_FromOrdinal(mirror);
}

/*[clinic input]
unicodedata.name_aliases

    chr: int(accept={str})
    /

Return a list of (alias, type) pairs in Unicode file order.
[clinic start generated code]*/

static PyObject *
unicodedata_name_aliases_impl(PyObject *module, int chr)
/*[clinic end generated code: output=5289ae41269d8f20 input=c476a1bbe3670b25]*/
{
    /* Locate the first alias and reuse the compressed names used by lookup(). */
    size_t lo = 0, hi = Py_ARRAY_LENGTH(name_aliases);
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (name_aliases[mid] < (Py_UCS4)chr) {
            lo = mid + 1;
        }
        else {
            hi = mid;
        }
    }

    size_t end = lo;
    while (end < Py_ARRAY_LENGTH(name_aliases) && name_aliases[end] == (Py_UCS4)chr) {
        end++;
    }
    PyObject *result = PyList_New((Py_ssize_t)(end - lo));
    if (!result) {
        return NULL;
    }
    for (size_t i = lo; i < end; i++) {
        char name[NAME_MAXLEN + 1];
        if (!_getucname(NULL, aliases_start + (Py_UCS4)i, name, NAME_MAXLEN, 1)) {
            Py_DECREF(result);
            PyErr_SetString(PyExc_SystemError, "missing Unicode alias name");
            return NULL;
        }
        PyObject *pair = Py_BuildValue("(ss)", name, name_alias_kinds[i]);
        if (!pair) {
            Py_DECREF(result);
            return NULL;
        }
        PyList_SET_ITEM(result, (Py_ssize_t)(i - lo), pair);
    }
    return result;
}

/*[clinic input]
unicodedata.radical_strokes

    chr: int(accept={str})
    /
    *
    include_variants: bool = False

Return all Unihan (radical, residual strokes) pairs for chr.

With include_variants=True, add the radical's apostrophe count to each pair.
Return an empty list when there is no kRSUnicode entry.
[clinic start generated code]*/

static PyObject *
unicodedata_radical_strokes_impl(PyObject *module, int chr,
                                 int include_variants)
/*[clinic end generated code: output=7393bfe84458f97f input=d9270d41d8fe72ac]*/
{
    unsigned int seq = get_radical_sequence(chr);
    unsigned int first = radical_offsets[seq];
    unsigned int end = radical_offsets[seq + 1];
    PyObject *result = PyList_New(end - first);
    if (!result) {
        return NULL;
    }
    for (unsigned int i = first; i < end; i++) {
        int radical = radical_strokes[i].radical;
        int residual = radical_strokes[i].residual;
        PyObject *entry = include_variants
            ? Py_BuildValue("(iii)", radical, residual, (int)radical_strokes[i].variant)
            : Py_BuildValue("(ii)", radical, residual);
        if (!entry) {
            Py_DECREF(result);
            return NULL;
        }
        PyList_SET_ITEM(result, i - first, entry);
    }
    return result;
}

/*[clinic input]
unicodedata.hangul_syllable_type

    chr: int(accept={str})
    /

Return the Hangul syllable type of chr, or NA if inapplicable.
[clinic start generated code]*/

static PyObject *
unicodedata_hangul_syllable_type_impl(PyObject *module, int chr)
/*[clinic end generated code: output=57449ffdb8028faf input=d9309d635a53b9f3]*/
{
    int index = get_hangul_syllable_type(chr);
    return PyUnicode_FromString(hangul_syllable_type_names[index]);
}

static PyMethodDef extra_methods[] = {
    UNICODEDATA_IS_DEFAULT_IGNORABLE_METHODDEF
    UNICODEDATA_IS_VARIATION_SELECTOR_METHODDEF
    UNICODEDATA_IS_DIACRITIC_METHODDEF
    UNICODEDATA_IS_IDEOGRAPHIC_METHODDEF
    UNICODEDATA_IS_UNIFIED_IDEOGRAPH_METHODDEF
    UNICODEDATA_IS_NONCHARACTER_METHODDEF
    UNICODEDATA_IS_BIDI_CONTROL_METHODDEF
    UNICODEDATA_IS_JOIN_CONTROL_METHODDEF
    UNICODEDATA_IS_WHITE_SPACE_METHODDEF
    UNICODEDATA_JOINING_TYPE_METHODDEF
    UNICODEDATA_JOINING_GROUP_METHODDEF
    UNICODEDATA_BIDI_PAIRED_BRACKET_METHODDEF
    UNICODEDATA_BIDI_PAIRED_BRACKET_TYPE_METHODDEF
    UNICODEDATA_BIDI_MIRRORING_GLYPH_METHODDEF
    UNICODEDATA_NAME_ALIASES_METHODDEF
    UNICODEDATA_RADICAL_STROKES_METHODDEF
    UNICODEDATA_HANGUL_SYLLABLE_TYPE_METHODDEF
    {NULL, NULL}
};

/* XXX Add doc strings. */

// List of functions used to define module functions *AND* unicodedata.UCD
// methods. For module functions, self is the module. For UCD methods, self
// is an UCD instance. The UCD_Check() macro is used to check if self is
// an UCD instance.
static PyMethodDef unicodedata_functions[] = {
    // Module only functions.
    UNICODEDATA_GRAPHEME_CLUSTER_BREAK_METHODDEF
    UNICODEDATA_INDIC_CONJUNCT_BREAK_METHODDEF
    UNICODEDATA_EXTENDED_PICTOGRAPHIC_METHODDEF
    UNICODEDATA_ITER_GRAPHEMES_METHODDEF
    UNICODEDATA_ISXIDSTART_METHODDEF
    UNICODEDATA_ISXIDCONTINUE_METHODDEF

    // The following definitions are shared between the module
    // and the UCD class.
    #define DB_methods (unicodedata_functions + 6)
        
    UNICODEDATA_UCD_DECIMAL_METHODDEF
    UNICODEDATA_UCD_DIGIT_METHODDEF
    UNICODEDATA_UCD_NUMERIC_METHODDEF
    UNICODEDATA_UCD_CATEGORY_METHODDEF
    UNICODEDATA_UCD_BIDIRECTIONAL_METHODDEF
    UNICODEDATA_UCD_COMBINING_METHODDEF
    UNICODEDATA_UCD_MIRRORED_METHODDEF
    UNICODEDATA_UCD_EAST_ASIAN_WIDTH_METHODDEF
    UNICODEDATA_UCD_SCRIPT_METHODDEF
    UNICODEDATA_UCD_BLOCK_METHODDEF
    UNICODEDATA_UCD_SCRIPT_EXTENSIONS_METHODDEF
    UNICODEDATA_UCD_INDIC_POSITIONAL_CATEGORY_METHODDEF
    UNICODEDATA_UCD_INDIC_SYLLABIC_CATEGORY_METHODDEF
    UNICODEDATA_UCD_WORD_BREAK_METHODDEF
    UNICODEDATA_UCD_SENTENCE_BREAK_METHODDEF
    UNICODEDATA_UCD_LINE_BREAK_METHODDEF
    UNICODEDATA_UCD_VERTICAL_ORIENTATION_METHODDEF
    UNICODEDATA_UCD_AGE_METHODDEF
    UNICODEDATA_UCD_TOTAL_STROKES_METHODDEF
    UNICODEDATA_UCD_DECOMPOSITION_METHODDEF
    UNICODEDATA_UCD_NAME_METHODDEF
    UNICODEDATA_UCD_LOOKUP_METHODDEF
    UNICODEDATA_UCD_IS_NORMALIZED_METHODDEF
    UNICODEDATA_UCD_NORMALIZE_METHODDEF
    UNICODEDATA_UCD_IS_EMOJI_METHODDEF
    UNICODEDATA_UCD_IS_EMOJI_PRESENTATION_METHODDEF
    UNICODEDATA_UCD_IS_EMOJI_MODIFIER_METHODDEF
    UNICODEDATA_UCD_IS_EMOJI_MODIFIER_BASE_METHODDEF
    UNICODEDATA_UCD_IS_EMOJI_COMPONENT_METHODDEF
    UNICODEDATA_UCD_IS_EXTENDED_PICTOGRAPHIC_METHODDEF


    {NULL, NULL}                /* sentinel */
};

static int
ucd_traverse(PyObject *self, visitproc visit, void *arg)
{
    PreviousDBVersion *db = PreviousDBVersion_CAST(self);
    Py_VISIT(Py_TYPE(self));
    Py_VISIT(db->property_value_aliases);
    Py_VISIT(db->property_value_by_alias);
    return 0;
}

static int
ucd_clear(PyObject *self)
{
    PreviousDBVersion *db = PreviousDBVersion_CAST(self);
    Py_CLEAR(db->property_value_aliases);
    Py_CLEAR(db->property_value_by_alias);
    return 0;
}

static void
ucd_dealloc(PyObject *self)
{
    PyTypeObject *tp = Py_TYPE(self);
    PyObject_GC_UnTrack(self);
    ucd_clear(self);
    PyObject_GC_Del(self);
    Py_DECREF(tp);
}

static PyType_Slot ucd_type_slots[] = {
#ifdef PYPY_VERSION
    {Py_tp_new, disallow_instantiation},
#endif
    {Py_tp_dealloc, ucd_dealloc},
    {Py_tp_traverse, ucd_traverse},
    {Py_tp_clear, ucd_clear},
    {Py_tp_getattro, PyObject_GenericGetAttr},
    {Py_tp_methods, DB_methods},
    {Py_tp_members, DB_members},
    {0, 0}
};

static PyType_Spec ucd_type_spec = {
    .name = "unicodedataplus.UCD",
    .basicsize = sizeof(PreviousDBVersion),
    .flags = (Py_TPFLAGS_DEFAULT | Py_TPFLAGS_DISALLOW_INSTANTIATION |
              Py_TPFLAGS_HAVE_GC | Py_TPFLAGS_IMMUTABLETYPE),
    .slots = ucd_type_slots
};


PyDoc_STRVAR(unicodedata_docstring,
"This module provides access to the Unicode Character Database which\n\
defines character properties for all Unicode characters. The data in\n\
this database is based on the UnicodeData.txt file version\n\
" UNIDATA_VERSION " which is publicly available from ftp://ftp.unicode.org/.\n\
\n\
The module uses the same names and symbols as defined by the\n\
UnicodeData File Format " UNIDATA_VERSION ".");

static int
unicodedata_traverse(PyObject *module, visitproc visit, void *arg)
{
    unicodedatastate *state = get_unicodedata_state(module);
    Py_VISIT(state->SegmentType);
    Py_VISIT(state->GraphemeBreakIteratorType);
    return 0;
}

static int
unicodedata_clear(PyObject *module)
{
    unicodedatastate *state = get_unicodedata_state(module);
    Py_CLEAR(state->SegmentType);
    Py_CLEAR(state->GraphemeBreakIteratorType);
    return 0;
}

static void
unicodedata_free(void *module)
{
    unicodedata_clear((PyObject *)module);
}

static int
unicodedata_exec(PyObject *module)
{
    if (PyModule_AddFunctions(module, extra_methods) < 0) {
        return -1;
    }
    unicodedatastate *state = get_unicodedata_state(module);

    PyObject *SegmentType = PyType_FromModuleAndSpec(module, &Segment_spec, NULL);
    if (SegmentType == NULL) {
        return -1;
    }
    state->SegmentType = SegmentType;

    PyObject *GraphemeBreakIteratorType = PyType_FromModuleAndSpec(module, &GraphemeBreakIterator_spec, NULL);
    if (GraphemeBreakIteratorType == NULL) {
        return -1;
    }
    state->GraphemeBreakIteratorType = GraphemeBreakIteratorType;

    if (PyModule_AddStringConstant(module, "unidata_version", UNIDATA_VERSION) < 0) {
        return -1;
    }

    PyTypeObject *ucd_type = (PyTypeObject *)PyType_FromSpec(&ucd_type_spec);
    if (ucd_type == NULL) {
        return -1;
    }

    if (PyModule_AddType(module, ucd_type) < 0) {
        Py_DECREF(ucd_type);
        return -1;
    }

    // Unicode database version 3.2.0 used by the IDNA encoding
    PyObject *v;
    v = new_previous_version(ucd_type, "3.2.0",
                             get_change_3_2_0, normalization_3_2_0);
    Py_DECREF(ucd_type);
    if (v == NULL) {
        return -1;
    }

    /* Keep a reference in each owner. Module attributes can be replaced
       while callers still hold a reference to the legacy database. */
    PreviousDBVersion *db = PreviousDBVersion_CAST(v);
    db->property_value_aliases = unicodedata_build_propval_aliases();
    if (db->property_value_aliases == NULL ||
        PyModule_AddObjectRef(module, "property_value_aliases",
                              db->property_value_aliases) < 0) {
        Py_DECREF(v);
        return -1;
    }
    db->property_value_by_alias = unicodedata_build_propval_by_alias();
    if (db->property_value_by_alias == NULL ||
        PyModule_AddObjectRef(module, "property_value_by_alias",
                              db->property_value_by_alias) < 0) {
        Py_DECREF(v);
        return -1;
    }

#if PY_MINOR_VERSION < 13
    if (PyModule_AddObject(module, "ucd_3_2_0", v) < 0) {
        Py_DECREF(v);
        return -1;
    }
#else
    if (PyModule_Add(module, "ucd_3_2_0", v) < 0) {
        return -1;
    }

    /* Export C API */
    if (PyModule_Add(module, "_ucnhash_CAPI", unicodedata_create_capi()) < 0) {
        return -1;
    }
#endif
    return 0;
}

static PyModuleDef_Slot unicodedata_slots[] = {
    {Py_mod_exec, unicodedata_exec},
#if PY_MINOR_VERSION >= 12
    {Py_mod_multiple_interpreters, Py_MOD_PER_INTERPRETER_GIL_SUPPORTED},
#endif
#if PY_MINOR_VERSION >= 13
    {Py_mod_gil, Py_MOD_GIL_NOT_USED},
#endif
    {0, NULL}
};

static struct PyModuleDef unicodedata_module = {
    PyModuleDef_HEAD_INIT,
    .m_name = "unicodedataplus",
    .m_doc = unicodedata_docstring,
    .m_size = sizeof(unicodedatastate),
    .m_methods = unicodedata_functions,
    .m_slots = unicodedata_slots,
    .m_traverse = unicodedata_traverse,
    .m_clear = unicodedata_clear,
    .m_free = unicodedata_free,
};

PyMODINIT_FUNC
PyInit_unicodedataplus(void)
{
    return PyModuleDef_Init(&unicodedata_module);
}


/*
Local variables:
c-basic-offset: 4
indent-tabs-mode: nil
End:
*/
