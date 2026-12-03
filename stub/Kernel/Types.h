#if !defined(Apoxi_Types_h)
#define Apoxi_Types_h

typedef int INT;
typedef unsigned int UINT;
typedef signed char INT8;
typedef unsigned char UINT8;
typedef short INT16;
typedef unsigned short UINT16;
typedef long INT32;
typedef unsigned long UINT32;
typedef long long INT64;
typedef unsigned long long UINT64;
typedef char BOOLEAN;
typedef wchar_t WCHAR;
typedef char CHAR;
typedef unsigned char BYTE;
typedef unsigned char UCHAR;
typedef long LONG;
typedef unsigned long ULONG;
typedef unsigned long DWORD;
typedef INT16 XYDIM;
typedef UINT16 KeyCode;
typedef UINT16 InputMapId;
typedef UINT16 DDrvAtom;
typedef DDrvAtom *DDrvAtomPtr;

#define HUGE
#define FAR
#define NEAR
#define FONT_HUGE

#if !defined(NULL)
#define NULL 0
#endif

#endif  // Apoxi_Types_h
