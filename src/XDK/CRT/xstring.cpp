// CompileFlags: /O1giy /Ob1 /GF /GX /Gy
/* std::_String_base::_Xran and _Xlen. The out-of-range and length checks of
   Dinkumware's basic_string<char> (instantiated in this object): each throws
   a standard exception built from a literal message.

   Object contents in the original, in address order: out_of_range's scalar
   deleting destructor (0x00182AC2) and destructor (0x00182ADE), _Xran,
   out_of_range's copy constructor (0x00182B29), _Xlen. Everything else this
   object instantiates (string's constructor from a literal and destructor,
   logic_error's members, length_error's members and vtable) was discarded by
   the linker in favour of the copies in the MUSASHI objects, which come first
   and are compiled with the game's flags (MUSASHI/Curves.cpp). Those are
   declared here without bodies: a body emits an /O1 COMDAT that the verifier
   compares with the copy the image kept, and the bodies of _Xran and _Xlen
   are the same either way (only the derived constructors are inlined). */
typedef unsigned int UINT;
#include <exception>
namespace std {
struct _String_base {
    void _Xlen() const;
    void _Xran() const;
};
// Layout: stand-in (basic_string and the exception classes declared by hand, standing for <stdexcept>, whose own classes give libcpmt's string.obj member for member; the gate compares their /O1 copies with the ones kept from other objects)
template <class _Elem> struct char_traits;
template <class _Ty> class allocator;
template <class _Elem, class _Traits, class _Ax> class basic_string : public _String_base {
public:
    basic_string(const _Elem *text);
    ~basic_string();

private:
    unsigned long _Alval; // the allocator, which has no members, and its padding
    union {
        _Elem _Buf[16];
        _Elem *_Ptr;
    } _Bx;
    UINT _Mysize;
    UINT _Myres;
};
typedef basic_string<char, char_traits<char>, allocator<char> > string;
class logic_error : public exception {
public:
    logic_error(const string &text);
    logic_error(const logic_error &other);
    virtual ~logic_error();
    virtual const char *what() const;

private:
    string message;
};
class length_error : public logic_error {
public:
    length_error(const string &text) : logic_error(text) {}
    length_error(const length_error &other);
    virtual ~length_error();
};
class out_of_range : public logic_error {
public:
    out_of_range(const string &text) : logic_error(text) {}
    virtual ~out_of_range() {}
};
}

// Address: 0x00182AC2
// Status: matching
// std::out_of_range's scalar deleting destructor, generated for the vtable at 0x001E4C54 by
// the inline virtual destructor above; this object comes first in the image, so its copy is
// the one kept.

// Address: 0x00182ADE
// Status: matching
// std::out_of_range::~out_of_range, inline in the class: stores the out_of_range vtable and
// tail-jumps to ~logic_error.

// Address: 0x00182ae9
// Status: matching
// Throws out_of_range("invalid string position").
void std::_String_base::_Xran() const {
    throw std::out_of_range("invalid string position");
}

// Address: 0x00182B29
// Status: matching
// Symbol: ??0out_of_range@std@@QAE@ABV01@@Z
// Implicit copy constructor used by the throw information: copies logic_error
// and installs the out_of_range vtable.

// Address: 0x00182b41
// Status: matching
// Throws length_error("string too long").
// Its unwind destructor shares the logic_error body through linker identical-code folding.
void std::_String_base::_Xlen() const {
    throw std::length_error("string too long");
}
