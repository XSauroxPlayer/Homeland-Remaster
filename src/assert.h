#ifndef _ASSERT_H_
#define _ASSERT_H_
//***************************************************************************
// assert.h
// written by Patrick Wyatt
//***************************************************************************



//***************************************************************************
// debugging on/off
//***************************************************************************
#define EXTENDED_ASSERT		1	// 0 in final -- print failed line of code
#define ENABLE_ASSERT		1	// 0 in final -- turn assertions on/off
//#define DEBUG_ASSERT		0	// 0 in final -- outputs a kind of trace to a file


//***************************************************************************
// assertions
//***************************************************************************
void __cdecl app_fatal(const char * pszFmt,...);
void app_assert(int);

#if DEBUG_ASSERT
	void debug_assert(int nLineNo, const char * pszFile, const char * pszFail, int iOK);
	void debug_comment(int nLineNo, const char *pszFile, const char *pszComment );
	#define app_assert(x) (debug_assert(__LINE__,__FILE__,#x,(x) ? 1 : 0))
	#define app_comment(x) (debug_assert(__LINE__,__FILE__,x, 1 ));
#elif ENABLE_ASSERT && EXTENDED_ASSERT
	void assert_fail(int nLineNo, const char * pszFile, const char * pszFail);
	void assert_ignore();
	#define app_assert(x) ((x) ? assert_ignore() : assert_fail(__LINE__,__FILE__,#x))
	#define app_comment(x)
#elif ENABLE_ASSERT
	void assert_fail(int nLineNo, const char * pszFile);
	void assert_ignore();
	#define app_assert(x) ((x) ? assert_ignore() : assert_fail(__LINE__,__FILE__))
	#define app_comment(x)
#else
	//#define app_assert(x) (x)	// perform any side effects like x++
	#define app_assert(x) ()	// perform any side effects like x++
	#define app_comment(x)
#endif

#endif