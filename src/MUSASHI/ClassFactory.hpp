/* JSRF Decompilation: MUSASHI/ClassFactory.hpp
The class factory interface (IClassFactory) that the entry points of the library's components
(the input wrapper, the sound system) hand out, and the helpers they share. Each component
has its own factory class (one vtable each, 0x001E20A0 and 0x001E38E4), whose QueryInterface
(0x00179350) and AddRef (0x00177FE0) are shared library bodies and whose Release (0x001664D0)
is one body folded across both.
*/

#ifndef MUSASHI_CLASSFACTORY_HPP
#define MUSASHI_CLASSFACTORY_HPP

#include "DirectInputWrapper.hpp"

#endif
