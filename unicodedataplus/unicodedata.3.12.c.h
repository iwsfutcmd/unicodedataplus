/*[clinic input]
preserve
[clinic start generated code]*/

PyDoc_STRVAR(unicodedata_UCD_decimal__doc__,
"decimal($self, chr, default=<unrepresentable>, /)\n"
"--\n"
"\n"
"Converts a Unicode character into its equivalent decimal value.\n"
"\n"
"Returns the decimal value assigned to the character chr as integer.\n"
"If no such value is defined, default is returned, or, if not given,\n"
"ValueError is raised.");

#define UNICODEDATA_UCD_DECIMAL_METHODDEF    \
    {"decimal", (PyCFunction)(void(*)(void))unicodedata_UCD_decimal, METH_FASTCALL, unicodedata_UCD_decimal__doc__},

static PyObject *
unicodedata_UCD_decimal_impl(PyObject *self, int chr,
                             PyObject *default_value);

static PyObject *
unicodedata_UCD_decimal(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    int chr;
    PyObject *default_value = NULL;

    if (nargs < 1) {
        PyErr_Format(PyExc_TypeError, "decimal expected at least 1 argument, got %zd", nargs);
        goto exit;
    }
    if (nargs > 2) {
        PyErr_Format(PyExc_TypeError, "decimal expected at most 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "decimal() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(args[0]) != 1) {
        PyErr_Format(PyExc_TypeError, "decimal() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(args[0], 0);
    if (nargs < 2) {
        goto skip_optional;
    }
    default_value = args[1];
skip_optional:
    return_value = unicodedata_UCD_decimal_impl(self, chr, default_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_digit__doc__,
"digit($self, chr, default=<unrepresentable>, /)\n"
"--\n"
"\n"
"Converts a Unicode character into its equivalent digit value.\n"
"\n"
"Returns the digit value assigned to the character chr as integer.\n"
"If no such value is defined, default is returned, or, if not given,\n"
"ValueError is raised.");

#define UNICODEDATA_UCD_DIGIT_METHODDEF    \
    {"digit", (PyCFunction)(void(*)(void))unicodedata_UCD_digit, METH_FASTCALL, unicodedata_UCD_digit__doc__},

static PyObject *
unicodedata_UCD_digit_impl(PyObject *self, int chr, PyObject *default_value);

static PyObject *
unicodedata_UCD_digit(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    int chr;
    PyObject *default_value = NULL;

    if (nargs < 1) {
        PyErr_Format(PyExc_TypeError, "digit expected at least 1 argument, got %zd", nargs);
        goto exit;
    }
    if (nargs > 2) {
        PyErr_Format(PyExc_TypeError, "digit expected at most 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "digit() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(args[0]) != 1) {
        PyErr_Format(PyExc_TypeError, "digit() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(args[0], 0);
    if (nargs < 2) {
        goto skip_optional;
    }
    default_value = args[1];
skip_optional:
    return_value = unicodedata_UCD_digit_impl(self, chr, default_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_numeric__doc__,
"numeric($self, chr, default=<unrepresentable>, /)\n"
"--\n"
"\n"
"Converts a Unicode character into its equivalent numeric value.\n"
"\n"
"Returns the numeric value assigned to the character chr as float.\n"
"If no such value is defined, default is returned, or, if not given,\n"
"ValueError is raised.");

#define UNICODEDATA_UCD_NUMERIC_METHODDEF    \
    {"numeric", (PyCFunction)(void(*)(void))unicodedata_UCD_numeric, METH_FASTCALL, unicodedata_UCD_numeric__doc__},

static PyObject *
unicodedata_UCD_numeric_impl(PyObject *self, int chr,
                             PyObject *default_value);

static PyObject *
unicodedata_UCD_numeric(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    int chr;
    PyObject *default_value = NULL;

    if (nargs < 1) {
        PyErr_Format(PyExc_TypeError, "numeric expected at least 1 argument, got %zd", nargs);
        goto exit;
    }
    if (nargs > 2) {
        PyErr_Format(PyExc_TypeError, "numeric expected at most 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "numeric() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(args[0]) != 1) {
        PyErr_Format(PyExc_TypeError, "numeric() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(args[0], 0);
    if (nargs < 2) {
        goto skip_optional;
    }
    default_value = args[1];
skip_optional:
    return_value = unicodedata_UCD_numeric_impl(self, chr, default_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_category__doc__,
"category($self, chr, /)\n"
"--\n"
"\n"
"Returns the general category assigned to the character chr as string.");

#define UNICODEDATA_UCD_CATEGORY_METHODDEF    \
    {"category", (PyCFunction)unicodedata_UCD_category, METH_O, unicodedata_UCD_category__doc__},

static PyObject *
unicodedata_UCD_category_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_category(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_category_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_bidirectional__doc__,
"bidirectional($self, chr, /)\n"
"--\n"
"\n"
"Returns the bidirectional class assigned to the character chr as string.\n"
"\n"
"If no such value is defined, an empty string is returned.");

#define UNICODEDATA_UCD_BIDIRECTIONAL_METHODDEF    \
    {"bidirectional", (PyCFunction)unicodedata_UCD_bidirectional, METH_O, unicodedata_UCD_bidirectional__doc__},

static PyObject *
unicodedata_UCD_bidirectional_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_bidirectional(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "bidirectional() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "bidirectional() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_bidirectional_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_combining__doc__,
"combining($self, chr, /)\n"
"--\n"
"\n"
"Returns the canonical combining class assigned to the character chr as integer.\n"
"\n"
"Returns 0 if no combining class is defined.");

#define UNICODEDATA_UCD_COMBINING_METHODDEF    \
    {"combining", (PyCFunction)unicodedata_UCD_combining, METH_O, unicodedata_UCD_combining__doc__},

static int
unicodedata_UCD_combining_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_combining(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;
    int _return_value;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "combining() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "combining() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    _return_value = unicodedata_UCD_combining_impl(self, chr);
    if ((_return_value == -1) && PyErr_Occurred()) {
        goto exit;
    }
    return_value = PyLong_FromLong((long)_return_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_mirrored__doc__,
"mirrored($self, chr, /)\n"
"--\n"
"\n"
"Returns the mirrored property assigned to the character chr as integer.\n"
"\n"
"Returns 1 if the character has been identified as a \"mirrored\"\n"
"character in bidirectional text, 0 otherwise.");

#define UNICODEDATA_UCD_MIRRORED_METHODDEF    \
    {"mirrored", (PyCFunction)unicodedata_UCD_mirrored, METH_O, unicodedata_UCD_mirrored__doc__},

static int
unicodedata_UCD_mirrored_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_mirrored(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;
    int _return_value;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "mirrored() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "mirrored() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    _return_value = unicodedata_UCD_mirrored_impl(self, chr);
    if ((_return_value == -1) && PyErr_Occurred()) {
        goto exit;
    }
    return_value = PyLong_FromLong((long)_return_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_east_asian_width__doc__,
"east_asian_width($self, chr, /)\n"
"--\n"
"\n"
"Returns the east asian width assigned to the character chr as string.");

#define UNICODEDATA_UCD_EAST_ASIAN_WIDTH_METHODDEF    \
    {"east_asian_width", (PyCFunction)unicodedata_UCD_east_asian_width, METH_O, unicodedata_UCD_east_asian_width__doc__},

static PyObject *
unicodedata_UCD_east_asian_width_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_east_asian_width(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "east_asian_width() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "east_asian_width() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_east_asian_width_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_script__doc__,
"script($self, chr, /)\n"
"--\n"
"\n"
"Returns the script of the character chr as string.");

#define UNICODEDATA_UCD_SCRIPT_METHODDEF    \
    {"script", (PyCFunction)unicodedata_UCD_script, METH_O, unicodedata_UCD_script__doc__},

static PyObject *
unicodedata_UCD_script_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_script(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "script() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "script() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_script_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_block__doc__,
"block($self, chr, /)\n"
"--\n"
"\n"
"Returns the block of the character chr as string.");

#define UNICODEDATA_UCD_BLOCK_METHODDEF    \
    {"block", (PyCFunction)unicodedata_UCD_block, METH_O, unicodedata_UCD_block__doc__},

static PyObject *
unicodedata_UCD_block_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_block(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "block() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "block() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_block_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_script_extensions__doc__,
"script_extensions($self, chr, /)\n"
"--\n"
"\n"
"Returns the script extensions of the character chr as a list of strings.");

#define UNICODEDATA_UCD_SCRIPT_EXTENSIONS_METHODDEF    \
    {"script_extensions", (PyCFunction)unicodedata_UCD_script_extensions, METH_O, unicodedata_UCD_script_extensions__doc__},

static PyObject *
unicodedata_UCD_script_extensions_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_script_extensions(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "script_extensions() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "script_extensions() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_script_extensions_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_indic_positional_category__doc__,
"indic_positional_category($self, chr, /)\n"
"--\n"
"\n"
"Returns the Indic Positional Category of the character chr as string.");

#define UNICODEDATA_UCD_INDIC_POSITIONAL_CATEGORY_METHODDEF    \
    {"indic_positional_category", (PyCFunction)unicodedata_UCD_indic_positional_category, METH_O, unicodedata_UCD_indic_positional_category__doc__},

static PyObject *
unicodedata_UCD_indic_positional_category_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_indic_positional_category(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "indic_positional_category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "indic_positional_category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_indic_positional_category_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_indic_syllabic_category__doc__,
"indic_syllabic_category($self, chr, /)\n"
"--\n"
"\n"
"Returns the Indic Syllabic Category of the character chr as string.");

#define UNICODEDATA_UCD_INDIC_SYLLABIC_CATEGORY_METHODDEF    \
    {"indic_syllabic_category", (PyCFunction)unicodedata_UCD_indic_syllabic_category, METH_O, unicodedata_UCD_indic_syllabic_category__doc__},

static PyObject *
unicodedata_UCD_indic_syllabic_category_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_indic_syllabic_category(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "indic_syllabic_category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "indic_syllabic_category() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_indic_syllabic_category_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_word_break__doc__,
"word_break($self, chr, /)\n"
"--\n"
"\n"
"Returns the Word Break property of the character chr as string.");

#define UNICODEDATA_UCD_WORD_BREAK_METHODDEF    \
    {"word_break", (PyCFunction)unicodedata_UCD_word_break, METH_O, unicodedata_UCD_word_break__doc__},

static PyObject *
unicodedata_UCD_word_break_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_word_break(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "word_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "word_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_word_break_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_sentence_break__doc__,
"sentence_break($self, chr, /)\n"
"--\n"
"\n"
"Returns the Sentence Break property of the character chr as string.");

#define UNICODEDATA_UCD_SENTENCE_BREAK_METHODDEF    \
    {"sentence_break", (PyCFunction)unicodedata_UCD_sentence_break, METH_O, unicodedata_UCD_sentence_break__doc__},

static PyObject *
unicodedata_UCD_sentence_break_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_sentence_break(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "sentence_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "sentence_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_sentence_break_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_line_break__doc__,
"line_break($self, chr, /)\n"
"--\n"
"\n"
"Returns the Line Break property of the character chr as string.");

#define UNICODEDATA_UCD_LINE_BREAK_METHODDEF    \
    {"line_break", (PyCFunction)unicodedata_UCD_line_break, METH_O, unicodedata_UCD_line_break__doc__},

static PyObject *
unicodedata_UCD_line_break_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_line_break(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "line_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "line_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_line_break_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_vertical_orientation__doc__,
"vertical_orientation($self, chr, /)\n"
"--\n"
"\n"
"Returns the Vertical Orientation property of the character chr as string.");

#define UNICODEDATA_UCD_VERTICAL_ORIENTATION_METHODDEF    \
    {"vertical_orientation", (PyCFunction)unicodedata_UCD_vertical_orientation, METH_O, unicodedata_UCD_vertical_orientation__doc__},

static PyObject *
unicodedata_UCD_vertical_orientation_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_vertical_orientation(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "vertical_orientation() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "vertical_orientation() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_vertical_orientation_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_age__doc__,
"age($self, chr, /)\n"
"--\n"
"\n"
"Returns the Age property of the character chr as string.");

#define UNICODEDATA_UCD_AGE_METHODDEF    \
    {"age", (PyCFunction)unicodedata_UCD_age, METH_O, unicodedata_UCD_age__doc__},

static PyObject *
unicodedata_UCD_age_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_age(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "age() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "age() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_age_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_total_strokes__doc__,
"total_strokes($self, chr, /, source=\'G\')\n"
"--\n"
"\n"
"Returns the total number of strokes of a character as integer. The optional \'source\' argument allows one to specify \'G\' (Simplified) or \'T\' (Traditional) stroke counts (default \'G\')\n"
"\n"
"If no such value is defined, returns 0.");

#define UNICODEDATA_UCD_TOTAL_STROKES_METHODDEF    \
    {"total_strokes", (PyCFunction)(void(*)(void))unicodedata_UCD_total_strokes, METH_VARARGS|METH_KEYWORDS, unicodedata_UCD_total_strokes__doc__},

static PyObject *
unicodedata_UCD_total_strokes_impl(PyObject *self, int chr,
                                   const char *source);

static PyObject *
unicodedata_UCD_total_strokes(PyObject *self, PyObject *args, PyObject *kwargs)
{
    PyObject *return_value = NULL;
    static char *_keywords[] = {"", "source", NULL};
    int chr;
    const char *source = "G";

    if (!PyArg_ParseTupleAndKeywords(args, kwargs, "C|s:total_strokes", _keywords,
        &chr, &source))
        goto exit;
    return_value = unicodedata_UCD_total_strokes_impl(self, chr, source);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_decomposition__doc__,
"decomposition($self, chr, /)\n"
"--\n"
"\n"
"Returns the character decomposition mapping assigned to the character chr as string.\n"
"\n"
"An empty string is returned in case no such mapping is defined.");

#define UNICODEDATA_UCD_DECOMPOSITION_METHODDEF    \
    {"decomposition", (PyCFunction)unicodedata_UCD_decomposition, METH_O, unicodedata_UCD_decomposition__doc__},

static PyObject *
unicodedata_UCD_decomposition_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_decomposition(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "decomposition() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "decomposition() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_decomposition_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_normalized__doc__,
"is_normalized($self, form, unistr, /)\n"
"--\n"
"\n"
"Return whether the Unicode string unistr is in the normal form \'form\'.\n"
"\n"
"Valid values for form are \'NFC\', \'NFKC\', \'NFD\', and \'NFKD\'.");

#define UNICODEDATA_UCD_IS_NORMALIZED_METHODDEF    \
    {"is_normalized", (PyCFunction)(void(*)(void))unicodedata_UCD_is_normalized, METH_FASTCALL, unicodedata_UCD_is_normalized__doc__},

static PyObject *
unicodedata_UCD_is_normalized_impl(PyObject *self, PyObject *form,
                                   PyObject *input);

static PyObject *
unicodedata_UCD_is_normalized(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    PyObject *form;
    PyObject *input;

    if (nargs != 2) {
        PyErr_Format(PyExc_TypeError, "is_normalized expected 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "is_normalized() argument 1 must be str, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    form = args[0];
    if (!PyUnicode_Check(args[1])) {
        PyErr_Format(PyExc_TypeError, "is_normalized() argument 2 must be str, not %.50s", args[1] == Py_None ? "None" : Py_TYPE(args[1])->tp_name);
        goto exit;
    }
    input = args[1];
    return_value = unicodedata_UCD_is_normalized_impl(self, form, input);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_normalize__doc__,
"normalize($self, form, unistr, /)\n"
"--\n"
"\n"
"Return the normal form \'form\' for the Unicode string unistr.\n"
"\n"
"Valid values for form are \'NFC\', \'NFKC\', \'NFD\', and \'NFKD\'.");

#define UNICODEDATA_UCD_NORMALIZE_METHODDEF    \
    {"normalize", (PyCFunction)(void(*)(void))unicodedata_UCD_normalize, METH_FASTCALL, unicodedata_UCD_normalize__doc__},

static PyObject *
unicodedata_UCD_normalize_impl(PyObject *self, PyObject *form,
                               PyObject *input);

static PyObject *
unicodedata_UCD_normalize(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    PyObject *form;
    PyObject *input;

    if (nargs != 2) {
        PyErr_Format(PyExc_TypeError, "normalize expected 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "normalize() argument 1 must be str, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    form = args[0];
    if (!PyUnicode_Check(args[1])) {
        PyErr_Format(PyExc_TypeError, "normalize() argument 2 must be str, not %.50s", args[1] == Py_None ? "None" : Py_TYPE(args[1])->tp_name);
        goto exit;
    }
    input = args[1];
    return_value = unicodedata_UCD_normalize_impl(self, form, input);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_name__doc__,
"name($self, chr, default=<unrepresentable>, /)\n"
"--\n"
"\n"
"Returns the name assigned to the character chr as a string.\n"
"\n"
"If no name is defined, default is returned, or, if not given,\n"
"ValueError is raised.");

#define UNICODEDATA_UCD_NAME_METHODDEF    \
    {"name", (PyCFunction)(void(*)(void))unicodedata_UCD_name, METH_FASTCALL, unicodedata_UCD_name__doc__},

static PyObject *
unicodedata_UCD_name_impl(PyObject *self, int chr, PyObject *default_value);

static PyObject *
unicodedata_UCD_name(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    int chr;
    PyObject *default_value = NULL;

    if (nargs < 1) {
        PyErr_Format(PyExc_TypeError, "name expected at least 1 argument, got %zd", nargs);
        goto exit;
    }
    if (nargs > 2) {
        PyErr_Format(PyExc_TypeError, "name expected at most 2 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "name() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(args[0]) != 1) {
        PyErr_Format(PyExc_TypeError, "name() argument 1 must be a unicode character, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(args[0], 0);
    if (nargs < 2) {
        goto skip_optional;
    }
    default_value = args[1];
skip_optional:
    return_value = unicodedata_UCD_name_impl(self, chr, default_value);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_isxidstart__doc__,
"isxidstart($module, chr, /)\n"
"--\n"
"\n"
"Return True if the character has the XID_Start property, else False.");

#define UNICODEDATA_ISXIDSTART_METHODDEF    \
    {"isxidstart", (PyCFunction)unicodedata_isxidstart, METH_O, unicodedata_isxidstart__doc__},

static PyObject *
unicodedata_isxidstart_impl(PyObject *module, int chr);

static PyObject *
unicodedata_isxidstart(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "isxidstart() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "isxidstart() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_isxidstart_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_isxidcontinue__doc__,
"isxidcontinue($module, chr, /)\n"
"--\n"
"\n"
"Return True if the character has the XID_Continue property, else False.");

#define UNICODEDATA_ISXIDCONTINUE_METHODDEF    \
    {"isxidcontinue", (PyCFunction)unicodedata_isxidcontinue, METH_O, unicodedata_isxidcontinue__doc__},

static PyObject *
unicodedata_isxidcontinue_impl(PyObject *module, int chr);

static PyObject *
unicodedata_isxidcontinue(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "isxidcontinue() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "isxidcontinue() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_isxidcontinue_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_lookup__doc__,
"lookup($self, name, /)\n"
"--\n"
"\n"
"Look up character by name.\n"
"\n"
"If a character with the given name is found, return the\n"
"corresponding character.  If not found, KeyError is raised.");

#define UNICODEDATA_UCD_LOOKUP_METHODDEF    \
    {"lookup", (PyCFunction)unicodedata_UCD_lookup, METH_O, unicodedata_UCD_lookup__doc__},

static PyObject *
unicodedata_UCD_lookup_impl(PyObject *self, const char *name,
                            Py_ssize_t name_length);

static PyObject *
unicodedata_UCD_lookup(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    const char *name;
    Py_ssize_t name_length;

    if (!PyArg_Parse(arg, "s#:lookup", &name, &name_length)) {
        goto exit;
    }
    return_value = unicodedata_UCD_lookup_impl(self, name, name_length);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_iter_graphemes__doc__,
"iter_graphemes($module, unistr, start=0, end=sys.maxsize, /)\n"
"--\n"
"\n"
"Returns an iterator to iterate over grapheme clusters.\n"
"\n"
"It uses extended grapheme cluster rules from TR29.");

#define UNICODEDATA_ITER_GRAPHEMES_METHODDEF    \
    {"iter_graphemes", (PyCFunction)(void(*)(void))unicodedata_iter_graphemes, METH_FASTCALL, unicodedata_iter_graphemes__doc__},

static PyObject *
unicodedata_iter_graphemes_impl(PyObject *module, PyObject *unistr,
                                Py_ssize_t start, Py_ssize_t end);

static PyObject *
unicodedata_iter_graphemes(PyObject *module, PyObject *const *args, Py_ssize_t nargs)
{
    PyObject *return_value = NULL;
    PyObject *unistr;
    Py_ssize_t start = 0;
    Py_ssize_t end = PY_SSIZE_T_MAX;

    if (nargs < 1) {
        PyErr_Format(PyExc_TypeError, "iter_graphemes expected at least 1 argument, got %zd", nargs);
        goto exit;
    }
    if (nargs > 3) {
        PyErr_Format(PyExc_TypeError, "iter_graphemes expected at most 3 arguments, got %zd", nargs);
        goto exit;
    }
    if (!PyUnicode_Check(args[0])) {
        PyErr_Format(PyExc_TypeError, "iter_graphemes() argument 1 must be str, not %.50s", args[0] == Py_None ? "None" : Py_TYPE(args[0])->tp_name);
        goto exit;
    }
    unistr = args[0];
    if (nargs < 2) {
        goto skip_optional;
    }
    {
        Py_ssize_t ival = -1;
        PyObject *iobj = PyNumber_Index(args[1]);
        if (iobj != NULL) {
            ival = PyLong_AsSsize_t(iobj);
            Py_DECREF(iobj);
        }
        if (ival == -1 && PyErr_Occurred()) {
            goto exit;
        }
        start = ival;
    }
    if (nargs < 3) {
        goto skip_optional;
    }
    {
        Py_ssize_t ival = -1;
        PyObject *iobj = PyNumber_Index(args[2]);
        if (iobj != NULL) {
            ival = PyLong_AsSsize_t(iobj);
            Py_DECREF(iobj);
        }
        if (ival == -1 && PyErr_Occurred()) {
            goto exit;
        }
        end = ival;
    }
skip_optional:
    return_value = unicodedata_iter_graphemes_impl(module, unistr, start, end);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_grapheme_cluster_break__doc__,
"grapheme_cluster_break($module, chr, /)\n"
"--\n"
"\n"
"Returns the Grapheme_Cluster_Break property assigned to the character.");

#define UNICODEDATA_GRAPHEME_CLUSTER_BREAK_METHODDEF    \
    {"grapheme_cluster_break", (PyCFunction)unicodedata_grapheme_cluster_break, METH_O, unicodedata_grapheme_cluster_break__doc__},

static PyObject *
unicodedata_grapheme_cluster_break_impl(PyObject *module, int chr);

static PyObject *
unicodedata_grapheme_cluster_break(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "grapheme_cluster_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "grapheme_cluster_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_grapheme_cluster_break_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_indic_conjunct_break__doc__,
"indic_conjunct_break($module, chr, /)\n"
"--\n"
"\n"
"Returns the Indic_Conjunct_Break property assigned to the character.");

#define UNICODEDATA_INDIC_CONJUNCT_BREAK_METHODDEF    \
    {"indic_conjunct_break", (PyCFunction)unicodedata_indic_conjunct_break, METH_O, unicodedata_indic_conjunct_break__doc__},

static PyObject *
unicodedata_indic_conjunct_break_impl(PyObject *module, int chr);

static PyObject *
unicodedata_indic_conjunct_break(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "indic_conjunct_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "indic_conjunct_break() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_indic_conjunct_break_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_extended_pictographic__doc__,
"extended_pictographic($module, chr, /)\n"
"--\n"
"\n"
"Returns the Extended_Pictographic property assigned to the character, as boolean.");

#define UNICODEDATA_EXTENDED_PICTOGRAPHIC_METHODDEF    \
    {"extended_pictographic", (PyCFunction)unicodedata_extended_pictographic, METH_O, unicodedata_extended_pictographic__doc__},

static PyObject *
unicodedata_extended_pictographic_impl(PyObject *module, int chr);

static PyObject *
unicodedata_extended_pictographic(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "extended_pictographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "extended_pictographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_extended_pictographic_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_emoji__doc__,
"is_emoji($self, chr, /)\n"
"--\n"
"\n"
"Returns True if chr is Emoji=Yes.");

#define UNICODEDATA_UCD_IS_EMOJI_METHODDEF    \
    {"is_emoji", (PyCFunction)unicodedata_UCD_is_emoji, METH_O, unicodedata_UCD_is_emoji__doc__},

static PyObject *
unicodedata_UCD_is_emoji_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_emoji(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_emoji() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_emoji() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_emoji_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_emoji_presentation__doc__,
"is_emoji_presentation($self, chr, /)\n"
"--\n"
"\n"
"Returns True if chr is Emoji_Presentation=Yes.");

#define UNICODEDATA_UCD_IS_EMOJI_PRESENTATION_METHODDEF    \
    {"is_emoji_presentation", (PyCFunction)unicodedata_UCD_is_emoji_presentation, METH_O, unicodedata_UCD_is_emoji_presentation__doc__},

static PyObject *
unicodedata_UCD_is_emoji_presentation_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_emoji_presentation(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_emoji_presentation() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_emoji_presentation() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_emoji_presentation_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_emoji_modifier__doc__,
"is_emoji_modifier($self, chr, /)\n"
"--\n"
"\n"
"Returns True if chr is Emoji_Modifier=Yes.");

#define UNICODEDATA_UCD_IS_EMOJI_MODIFIER_METHODDEF    \
    {"is_emoji_modifier", (PyCFunction)unicodedata_UCD_is_emoji_modifier, METH_O, unicodedata_UCD_is_emoji_modifier__doc__},

static PyObject *
unicodedata_UCD_is_emoji_modifier_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_emoji_modifier(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_emoji_modifier() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_emoji_modifier() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_emoji_modifier_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_emoji_modifier_base__doc__,
"is_emoji_modifier_base($self, chr, /)\n"
"--\n"
"\n"
"Returns True if chr is Emoji_Modifier_Base=Yes.");

#define UNICODEDATA_UCD_IS_EMOJI_MODIFIER_BASE_METHODDEF    \
    {"is_emoji_modifier_base", (PyCFunction)unicodedata_UCD_is_emoji_modifier_base, METH_O, unicodedata_UCD_is_emoji_modifier_base__doc__},

static PyObject *
unicodedata_UCD_is_emoji_modifier_base_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_emoji_modifier_base(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_emoji_modifier_base() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_emoji_modifier_base() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_emoji_modifier_base_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_emoji_component__doc__,
"is_emoji_component($self, chr, /)\n"
"--\n"
"\n"
"Returns True if chr is Emoji_Component=Yes.");

#define UNICODEDATA_UCD_IS_EMOJI_COMPONENT_METHODDEF    \
    {"is_emoji_component", (PyCFunction)unicodedata_UCD_is_emoji_component, METH_O, unicodedata_UCD_is_emoji_component__doc__},

static PyObject *
unicodedata_UCD_is_emoji_component_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_emoji_component(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_emoji_component() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_emoji_component() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_emoji_component_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_UCD_is_extended_pictographic__doc__,
"is_extended_pictographic($self, chr, /)\n"
"--\n"
"\n"
"Alias for extended_pictographic(), for backward compatibility.");

#define UNICODEDATA_UCD_IS_EXTENDED_PICTOGRAPHIC_METHODDEF    \
    {"is_extended_pictographic", (PyCFunction)unicodedata_UCD_is_extended_pictographic, METH_O, unicodedata_UCD_is_extended_pictographic__doc__},

static PyObject *
unicodedata_UCD_is_extended_pictographic_impl(PyObject *self, int chr);

static PyObject *
unicodedata_UCD_is_extended_pictographic(PyObject *self, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_extended_pictographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_extended_pictographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_UCD_is_extended_pictographic_impl(self, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_default_ignorable__doc__,
"is_default_ignorable($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Default_Ignorable_Code_Point property.");

#define UNICODEDATA_IS_DEFAULT_IGNORABLE_METHODDEF    \
    {"is_default_ignorable", (PyCFunction)unicodedata_is_default_ignorable, METH_O, unicodedata_is_default_ignorable__doc__},

static PyObject *
unicodedata_is_default_ignorable_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_default_ignorable(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_default_ignorable() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_default_ignorable() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_default_ignorable_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_variation_selector__doc__,
"is_variation_selector($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Variation_Selector property.");

#define UNICODEDATA_IS_VARIATION_SELECTOR_METHODDEF    \
    {"is_variation_selector", (PyCFunction)unicodedata_is_variation_selector, METH_O, unicodedata_is_variation_selector__doc__},

static PyObject *
unicodedata_is_variation_selector_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_variation_selector(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_variation_selector() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_variation_selector() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_variation_selector_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_diacritic__doc__,
"is_diacritic($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Diacritic property.");

#define UNICODEDATA_IS_DIACRITIC_METHODDEF    \
    {"is_diacritic", (PyCFunction)unicodedata_is_diacritic, METH_O, unicodedata_is_diacritic__doc__},

static PyObject *
unicodedata_is_diacritic_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_diacritic(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_diacritic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_diacritic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_diacritic_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_ideographic__doc__,
"is_ideographic($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Ideographic property.");

#define UNICODEDATA_IS_IDEOGRAPHIC_METHODDEF    \
    {"is_ideographic", (PyCFunction)unicodedata_is_ideographic, METH_O, unicodedata_is_ideographic__doc__},

static PyObject *
unicodedata_is_ideographic_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_ideographic(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_ideographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_ideographic() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_ideographic_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_unified_ideograph__doc__,
"is_unified_ideograph($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Unified_Ideograph property.");

#define UNICODEDATA_IS_UNIFIED_IDEOGRAPH_METHODDEF    \
    {"is_unified_ideograph", (PyCFunction)unicodedata_is_unified_ideograph, METH_O, unicodedata_is_unified_ideograph__doc__},

static PyObject *
unicodedata_is_unified_ideograph_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_unified_ideograph(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_unified_ideograph() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_unified_ideograph() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_unified_ideograph_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_noncharacter__doc__,
"is_noncharacter($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Noncharacter_Code_Point property.");

#define UNICODEDATA_IS_NONCHARACTER_METHODDEF    \
    {"is_noncharacter", (PyCFunction)unicodedata_is_noncharacter, METH_O, unicodedata_is_noncharacter__doc__},

static PyObject *
unicodedata_is_noncharacter_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_noncharacter(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_noncharacter() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_noncharacter() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_noncharacter_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_bidi_control__doc__,
"is_bidi_control($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Bidi_Control property.");

#define UNICODEDATA_IS_BIDI_CONTROL_METHODDEF    \
    {"is_bidi_control", (PyCFunction)unicodedata_is_bidi_control, METH_O, unicodedata_is_bidi_control__doc__},

static PyObject *
unicodedata_is_bidi_control_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_bidi_control(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_bidi_control() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_bidi_control() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_bidi_control_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_join_control__doc__,
"is_join_control($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the Join_Control property.");

#define UNICODEDATA_IS_JOIN_CONTROL_METHODDEF    \
    {"is_join_control", (PyCFunction)unicodedata_is_join_control, METH_O, unicodedata_is_join_control__doc__},

static PyObject *
unicodedata_is_join_control_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_join_control(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_join_control() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_join_control() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_join_control_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_is_white_space__doc__,
"is_white_space($module, chr, /)\n"
"--\n"
"\n"
"Return True if chr has the White_Space property.");

#define UNICODEDATA_IS_WHITE_SPACE_METHODDEF    \
    {"is_white_space", (PyCFunction)unicodedata_is_white_space, METH_O, unicodedata_is_white_space__doc__},

static PyObject *
unicodedata_is_white_space_impl(PyObject *module, int chr);

static PyObject *
unicodedata_is_white_space(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "is_white_space() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "is_white_space() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_is_white_space_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_joining_type__doc__,
"joining_type($module, chr, /)\n"
"--\n"
"\n"
"Return the Unicode Joining_Type property of chr.");

#define UNICODEDATA_JOINING_TYPE_METHODDEF    \
    {"joining_type", (PyCFunction)unicodedata_joining_type, METH_O, unicodedata_joining_type__doc__},

static PyObject *
unicodedata_joining_type_impl(PyObject *module, int chr);

static PyObject *
unicodedata_joining_type(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "joining_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "joining_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_joining_type_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_joining_group__doc__,
"joining_group($module, chr, /)\n"
"--\n"
"\n"
"Return the Unicode Joining_Group property of chr.");

#define UNICODEDATA_JOINING_GROUP_METHODDEF    \
    {"joining_group", (PyCFunction)unicodedata_joining_group, METH_O, unicodedata_joining_group__doc__},

static PyObject *
unicodedata_joining_group_impl(PyObject *module, int chr);

static PyObject *
unicodedata_joining_group(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "joining_group() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "joining_group() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_joining_group_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_bidi_paired_bracket__doc__,
"bidi_paired_bracket($module, chr, /)\n"
"--\n"
"\n"
"Return the Unicode paired bracket of chr, or None if absent.");

#define UNICODEDATA_BIDI_PAIRED_BRACKET_METHODDEF    \
    {"bidi_paired_bracket", (PyCFunction)unicodedata_bidi_paired_bracket, METH_O, unicodedata_bidi_paired_bracket__doc__},

static PyObject *
unicodedata_bidi_paired_bracket_impl(PyObject *module, int chr);

static PyObject *
unicodedata_bidi_paired_bracket(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "bidi_paired_bracket() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "bidi_paired_bracket() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_bidi_paired_bracket_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_bidi_paired_bracket_type__doc__,
"bidi_paired_bracket_type($module, chr, /)\n"
"--\n"
"\n"
"Return the bracket type of chr as Open, Close or None (a string).");

#define UNICODEDATA_BIDI_PAIRED_BRACKET_TYPE_METHODDEF    \
    {"bidi_paired_bracket_type", (PyCFunction)unicodedata_bidi_paired_bracket_type, METH_O, unicodedata_bidi_paired_bracket_type__doc__},

static PyObject *
unicodedata_bidi_paired_bracket_type_impl(PyObject *module, int chr);

static PyObject *
unicodedata_bidi_paired_bracket_type(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "bidi_paired_bracket_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "bidi_paired_bracket_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_bidi_paired_bracket_type_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_bidi_mirroring_glyph__doc__,
"bidi_mirroring_glyph($module, chr, /)\n"
"--\n"
"\n"
"Return the Unicode mirroring glyph of chr, or None if absent.");

#define UNICODEDATA_BIDI_MIRRORING_GLYPH_METHODDEF    \
    {"bidi_mirroring_glyph", (PyCFunction)unicodedata_bidi_mirroring_glyph, METH_O, unicodedata_bidi_mirroring_glyph__doc__},

static PyObject *
unicodedata_bidi_mirroring_glyph_impl(PyObject *module, int chr);

static PyObject *
unicodedata_bidi_mirroring_glyph(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "bidi_mirroring_glyph() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "bidi_mirroring_glyph() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_bidi_mirroring_glyph_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_name_aliases__doc__,
"name_aliases($module, chr, /)\n"
"--\n"
"\n"
"Return a list of (alias, type) pairs in Unicode file order.");

#define UNICODEDATA_NAME_ALIASES_METHODDEF    \
    {"name_aliases", (PyCFunction)unicodedata_name_aliases, METH_O, unicodedata_name_aliases__doc__},

static PyObject *
unicodedata_name_aliases_impl(PyObject *module, int chr);

static PyObject *
unicodedata_name_aliases(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "name_aliases() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "name_aliases() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_name_aliases_impl(module, chr);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_radical_strokes__doc__,
"radical_strokes($module, chr, /, *, include_variants=False)\n"
"--\n"
"\n"
"Return all Unihan (radical, residual strokes) pairs for chr.\n"
"\n"
"With include_variants=True, add the radical\'s apostrophe count to each pair.\n"
"Return an empty list when there is no kRSUnicode entry.");

#define UNICODEDATA_RADICAL_STROKES_METHODDEF    \
    {"radical_strokes", (PyCFunction)(void(*)(void))unicodedata_radical_strokes, METH_VARARGS|METH_KEYWORDS, unicodedata_radical_strokes__doc__},

static PyObject *
unicodedata_radical_strokes_impl(PyObject *module, int chr,
                                 int include_variants);

static PyObject *
unicodedata_radical_strokes(PyObject *module, PyObject *args, PyObject *kwargs)
{
    PyObject *return_value = NULL;
    static char *_keywords[] = {"", "include_variants", NULL};
    int chr;
    int include_variants = 0;

    if (!PyArg_ParseTupleAndKeywords(args, kwargs, "C|$p:radical_strokes", _keywords,
        &chr, &include_variants))
        goto exit;
    return_value = unicodedata_radical_strokes_impl(module, chr, include_variants);

exit:
    return return_value;
}

PyDoc_STRVAR(unicodedata_hangul_syllable_type__doc__,
"hangul_syllable_type($module, chr, /)\n"
"--\n"
"\n"
"Return the Hangul syllable type of chr, or NA if inapplicable.");

#define UNICODEDATA_HANGUL_SYLLABLE_TYPE_METHODDEF    \
    {"hangul_syllable_type", (PyCFunction)unicodedata_hangul_syllable_type, METH_O, unicodedata_hangul_syllable_type__doc__},

static PyObject *
unicodedata_hangul_syllable_type_impl(PyObject *module, int chr);

static PyObject *
unicodedata_hangul_syllable_type(PyObject *module, PyObject *arg)
{
    PyObject *return_value = NULL;
    int chr;

    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError, "hangul_syllable_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    if (PyUnicode_GET_LENGTH(arg) != 1) {
        PyErr_Format(PyExc_TypeError, "hangul_syllable_type() argument must be a unicode character, not %.50s", arg == Py_None ? "None" : Py_TYPE(arg)->tp_name);
        goto exit;
    }
    chr = PyUnicode_READ_CHAR(arg, 0);
    return_value = unicodedata_hangul_syllable_type_impl(module, chr);

exit:
    return return_value;
}
/*[clinic end generated code: output=2f0385a6cc14b558 input=a9049054013a1b77]*/
