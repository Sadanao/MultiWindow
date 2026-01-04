#include "CResourceUtility.h"
#include <charconv>
#include <cctype>

DWORD CResourceUtility::CopyDataToVariable( LPVOID o_lpDest, LPBYTE& i_lpbtSrc, size_t i_LenInByte, bool i_bMoveFlg )
{
    if( !o_lpDest || !i_lpbtSrc || !i_LenInByte ) return 0;

    CopyMemory( o_lpDest, i_lpbtSrc, i_LenInByte );
    if( i_bMoveFlg ) i_lpbtSrc += i_LenInByte;
    return static_cast<DWORD>( i_LenInByte );
}

DWORD CResourceUtility::CopyStringToVariable( std::wstring& o_wstDest, LPBYTE& i_lpbtSrc )
{
    if( !i_lpbtSrc ) return 0;

    o_wstDest = (LPWSTR)i_lpbtSrc;
    i_lpbtSrc += sizeof( WCHAR ) * ( o_wstDest.size() + 1 );

    return static_cast<DWORD>( sizeof( WCHAR ) * ( o_wstDest.size() + 1 ) );
}

void CResourceUtility::CopyVariableToData( LPBYTE& o_lpbtDest, LPVOID i_lpSrc, size_t i_LenInByte, bool i_bMoveFlg )
{
    if( !o_lpbtDest || !i_lpSrc || !i_LenInByte ) return;

    CopyMemory( o_lpbtDest, i_lpSrc, i_LenInByte );
    if( i_bMoveFlg ) o_lpbtDest += i_LenInByte;
}

void CResourceUtility::CopyVariableToString( LPBYTE& o_lpbtDest, std::wstring& i_wstSrc, bool i_bAddNullFlg )
{
    if( !o_lpbtDest ) return;

    if( i_bAddNullFlg )
    {
        if( !i_wstSrc.size() ) ZeroMemory( o_lpbtDest, sizeof( WCHAR ) );
        else CopyMemory( o_lpbtDest, (LPWSTR)i_wstSrc.c_str(),
                         sizeof( WCHAR ) * ( i_wstSrc.size() + 1 ) );
        o_lpbtDest += sizeof( WCHAR ) * ( i_wstSrc.size() + 1 );
    }
    else
    {
        if( !i_wstSrc.size() ) return;
        else CopyMemory( o_lpbtDest, (LPWSTR)i_wstSrc.c_str(), sizeof( WCHAR ) * i_wstSrc.size() );
        o_lpbtDest += sizeof( WCHAR ) * i_wstSrc.size();
    }
}

void CResourceUtility::ConvertEscCodeToText( std::wstring i_wstSrc, std::wstring& o_wstDest )
{
    o_wstDest.clear();
    for( UINT i = 0; i < i_wstSrc.size(); i++ )
    {
        if( i_wstSrc[i] == '\a' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'a' );
        }
        else if( i_wstSrc[i] == '\b' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'b' );
        }
        else if( i_wstSrc[i] == '\f' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'f' );
        }
        else if( i_wstSrc[i] == '\n' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'n' );
        }
        else if( i_wstSrc[i] == '\r' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'r' );
        }
        else if( i_wstSrc[i] == '\t' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 't' );
        }
        else if( i_wstSrc[i] == '\v' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'v' );
        }
        else if( i_wstSrc[i] == '\'' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\'' );
        }
        else if( i_wstSrc[i] == '\"' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\"' );
        }
        else if( i_wstSrc[i] == '\\' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\\' );
        }
        //else if( i_wstSrc[i] == '\?' )
        //{
        //    o_wstDest.push_back( '\\' );
        //    o_wstDest.push_back( '\?' );
        //}
        else if( i_wstSrc[i] == '\0' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '0' );
        }
        else o_wstDest.push_back( i_wstSrc[i] );
    }
}

void CResourceUtility::ConvertTextToEscCode( std::wstring i_wstSrc, std::wstring& o_wstDest )
{
    o_wstDest.clear();
    for( int i = 0; i < (int)i_wstSrc.size(); i++ )
    {
        if( i_wstSrc[i] == '\\' )
        {
            i++;

            if( i_wstSrc[i] == 'a' ) o_wstDest.push_back( '\a' );
            else if( i_wstSrc[i] == 'b' ) o_wstDest.push_back( '\b' );
            else if( i_wstSrc[i] == 'f' ) o_wstDest.push_back( '\f' );
            else if( i_wstSrc[i] == 'n' ) o_wstDest.push_back( '\n' );
            else if( i_wstSrc[i] == 'r' ) o_wstDest.push_back( '\r' );
            else if( i_wstSrc[i] == 't' ) o_wstDest.push_back( '\t' );
            else if( i_wstSrc[i] == 'v' ) o_wstDest.push_back( '\v' );
            else if( i_wstSrc[i] == '\'' ) o_wstDest.push_back( '\'' );
            else if( i_wstSrc[i] == '\"' ) o_wstDest.push_back( '\"' );
            else if( i_wstSrc[i] == '\\' ) o_wstDest.push_back( '\\' );
            //else if( i_wstSrc[i] == '\?' ) o_wstDest.push_back( '\?' );
            else if( i_wstSrc[i] == '\0' ) o_wstDest.push_back( '\0' );
            else
            {
                o_wstDest.push_back( '\\' );
                o_wstDest.push_back( i_wstSrc[i] );
            }
        }
        else o_wstDest.push_back( i_wstSrc[i] );
    }
}

void CResourceUtility::ConvertEscCodeToText( const LPWSTR i_lpwsSrc, size_t i_SrcSize,
                           LPWSTR o_lpwsDest, size_t i_DestSize )
{
    if( !o_lpwsDest ) return;
    ZeroMemory( o_lpwsDest, sizeof( WCHAR ) * i_DestSize );
    if( !i_lpwsSrc ) return;
    for( size_t i = 0, j = 0;
         i < i_SrcSize && j < ( i_DestSize - 1 ); i++ )
    {
        if( i_lpwsSrc[i] == '\a' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'a';
        }
        else if( i_lpwsSrc[i] == '\b' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'b';
        }
        else if( i_lpwsSrc[i] == '\f' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'f';
        }
        else if( i_lpwsSrc[i] == '\n' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'n';
        }
        else if( i_lpwsSrc[i] == '\r' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'r';
        }
        else if( i_lpwsSrc[i] == '\t' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 't';
        }
        else if( i_lpwsSrc[i] == '\v' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'v';
        }
        else if( i_lpwsSrc[i] == '\'' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\'';
        }
        else if( i_lpwsSrc[i] == '\"' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\"';
        }
        else if( i_lpwsSrc[i] == '\\' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\\';
        }
        //else if( i_lpwsSrc[i] == '\?' )
        //{
        //    o_lpwsDest[j] = '\\';
        //    j++;
        //    o_lpwsDest[j] = '\?';
        //}
        else if( i_lpwsSrc[i] == '\0' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '0';
        }
        else o_lpwsDest[j] = i_lpwsSrc[i];
        j++;
    }
}

void CResourceUtility::ConvertTextToEscCode( const LPWSTR i_lpwsSrc, size_t i_SrcSize,
                           LPWSTR o_lpwsDest, size_t i_DestSize )
{
    if( !o_lpwsDest ) return;
    ZeroMemory( o_lpwsDest, sizeof( WCHAR ) * i_DestSize );
    if( !i_lpwsSrc ) return;
    for( size_t i = 0, j = 0;
         i < i_SrcSize && j < ( i_DestSize - 1 ); i++ )
    {
        if( i_lpwsSrc[i] == '\\' )
        {
            i++;

            if( i_lpwsSrc[i] == 'a' ) o_lpwsDest[j] = '\a';
            else if( i_lpwsSrc[i] == 'b' ) o_lpwsDest[j] = '\b';
            else if( i_lpwsSrc[i] == 'f' ) o_lpwsDest[j] = '\f';
            else if( i_lpwsSrc[i] == 'n' ) o_lpwsDest[j] = '\n';
            else if( i_lpwsSrc[i] == 'r' ) o_lpwsDest[j] = '\r';
            else if( i_lpwsSrc[i] == 't' ) o_lpwsDest[j] = '\t';
            else if( i_lpwsSrc[i] == 'v' ) o_lpwsDest[j] = '\v';
            else if( i_lpwsSrc[i] == '\'' ) o_lpwsDest[j] = '\'';
            else if( i_lpwsSrc[i] == '\"' ) o_lpwsDest[j] = '\"';
            else if( i_lpwsSrc[i] == '\\' ) o_lpwsDest[j] = '\\';
            //else if( i_lpwsSrc[i] == '\?' ) o_lpwsDest[j] = '\?';
            else if( i_lpwsSrc[i] == '\0' ) o_lpwsDest[j] = '\0';
            else
            {
                o_lpwsDest[j] = '\\';
                j++;
                o_lpwsDest[j] = i_lpwsSrc[i];
            }
        }
        else o_lpwsDest[j] = i_lpwsSrc[i];
        j++;
    }
}

void CResourceUtility::ConvertEscCodeToText( std::wstring i_wstSrc, LPWSTR o_lpwsDest, size_t i_DestSize )
{
    if( !o_lpwsDest ) return;
    ZeroMemory( o_lpwsDest, sizeof( WCHAR ) * i_DestSize );
    for( size_t i = 0, j = 0;
         i < i_wstSrc.size() && j < ( i_DestSize - 1 ); i++ )
    {
        if( i_wstSrc[i] == '\a' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'a';
        }
        else if( i_wstSrc[i] == '\b' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'b';
        }
        else if( i_wstSrc[i] == '\f' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'f';
        }
        else if( i_wstSrc[i] == '\n' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'n';
        }
        else if( i_wstSrc[i] == '\r' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'r';
        }
        else if( i_wstSrc[i] == '\t' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 't';
        }
        else if( i_wstSrc[i] == '\v' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = 'v';
        }
        else if( i_wstSrc[i] == '\'' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\'';
        }
        else if( i_wstSrc[i] == '\"' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\"';
        }
        else if( i_wstSrc[i] == '\\' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '\\';
        }
        //else if( i_wstSrc[i] == '\?' )
        //{
        //    o_lpwsDest[j] = '\\';
        //    j++;
        //    o_lpwsDest[j] = '\?';
        //}
        else if( i_wstSrc[i] == '\0' )
        {
            o_lpwsDest[j] = '\\';
            j++;
            o_lpwsDest[j] = '0';
        }
        else o_lpwsDest[j] = i_wstSrc[i];
        j++;
    }
}

void CResourceUtility::ConvertTextToEscCode( std::wstring i_wstSrc, LPWSTR o_lpwsDest, size_t i_DestSize )
{
    if( !o_lpwsDest ) return;
    ZeroMemory( o_lpwsDest, sizeof( WCHAR ) * i_DestSize );
    for( size_t i = 0, j = 0;
         i < i_wstSrc.size() && j < ( i_DestSize - 1 ); i++ )
    {
        if( i_wstSrc[i] == '\\' )
        {
            i++;

            if( i_wstSrc[i] == 'a' ) o_lpwsDest[j] = '\a';
            else if( i_wstSrc[i] == 'b' ) o_lpwsDest[j] = '\b';
            else if( i_wstSrc[i] == 'f' ) o_lpwsDest[j] = '\f';
            else if( i_wstSrc[i] == 'n' ) o_lpwsDest[j] = '\n';
            else if( i_wstSrc[i] == 'r' ) o_lpwsDest[j] = '\r';
            else if( i_wstSrc[i] == 't' ) o_lpwsDest[j] = '\t';
            else if( i_wstSrc[i] == 'v' ) o_lpwsDest[j] = '\v';
            else if( i_wstSrc[i] == '\'' ) o_lpwsDest[j] = '\'';
            else if( i_wstSrc[i] == '\"' ) o_lpwsDest[j] = '\"';
            else if( i_wstSrc[i] == '\\' ) o_lpwsDest[j] = '\\';
            //else if( i_wstSrc[i] == '\?' ) o_lpwsDest[j] = '\?';
            else if( i_wstSrc[i] == '\0' ) o_lpwsDest[j] = '\0';
            else
            {
                o_lpwsDest[j] = '\\';
                j++;
                o_lpwsDest[j] = i_wstSrc[i];
            }
        }
        else o_lpwsDest[j] = i_wstSrc[i];
        j++;
    }
}
void CResourceUtility::ConvertEscCodeToText( const LPWSTR i_lpwsSrc, size_t i_SrcSize, std::wstring& o_wstDest )
{
    o_wstDest.clear();
    if( !i_lpwsSrc ) return;
    for( size_t i = 0; i < i_SrcSize; i++ )
    {
        if( i_lpwsSrc[i] == '\a' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'a' );
        }
        else if( i_lpwsSrc[i] == '\b' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'b' );
        }
        else if( i_lpwsSrc[i] == '\f' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'f' );
        }
        else if( i_lpwsSrc[i] == '\n' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'n' );
        }
        else if( i_lpwsSrc[i] == '\r' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'r' );
        }
        else if( i_lpwsSrc[i] == '\t' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 't' );
        }
        else if( i_lpwsSrc[i] == '\v' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( 'v' );
        }
        else if( i_lpwsSrc[i] == '\'' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\'' );
        }
        else if( i_lpwsSrc[i] == '\"' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\"' );
        }
        else if( i_lpwsSrc[i] == '\\' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '\\' );
        }
        //else if( i_lpwsSrc[i] == '\?' )
        //{
        //    o_wstDest.push_back( '\\' );
        //    o_wstDest.push_back( '\?' );
        //}
        else if( i_lpwsSrc[i] == '\0' )
        {
            o_wstDest.push_back( '\\' );
            o_wstDest.push_back( '0' );
        }
        else o_wstDest.push_back( i_lpwsSrc[i] );
    }
}

void CResourceUtility::ConvertTextToEscCode( const LPWSTR i_lpwsSrc, size_t i_SrcSize, std::wstring& o_wstDest )
{
    o_wstDest.clear();
    if( !i_lpwsSrc ) return;
    for( size_t i = 0; i < i_SrcSize; i++ )
    {
        if( i_lpwsSrc[i] == '\\' )
        {
            i++;

            if( i_lpwsSrc[i] == 'a' ) o_wstDest.push_back( '\a' );
            else if( i_lpwsSrc[i] == 'b' ) o_wstDest.push_back( '\b' );
            else if( i_lpwsSrc[i] == 'f' ) o_wstDest.push_back( '\f' );
            else if( i_lpwsSrc[i] == 'n' ) o_wstDest.push_back( '\n' );
            else if( i_lpwsSrc[i] == 'r' ) o_wstDest.push_back( '\r' );
            else if( i_lpwsSrc[i] == 't' ) o_wstDest.push_back( '\t' );
            else if( i_lpwsSrc[i] == 'v' ) o_wstDest.push_back( '\v' );
            else if( i_lpwsSrc[i] == '\'' ) o_wstDest.push_back( '\'' );
            else if( i_lpwsSrc[i] == '\"' ) o_wstDest.push_back( '\"' );
            else if( i_lpwsSrc[i] == '\\' ) o_wstDest.push_back( '\\' );
            //else if( i_lpwsSrc[i] == '\?' ) o_wstDest.push_back( '\?' );
            else if( i_lpwsSrc[i] == '\0' ) o_wstDest.push_back( '\0' );
            else
            {
                o_wstDest.push_back( '\\' );
                o_wstDest.push_back( i_lpwsSrc[i] );
            }
        }
        else o_wstDest.push_back( i_lpwsSrc[i] );
    }
}

std::string CResourceUtility::WideToUtf8( const std::wstring& i_wst )
{
    if( i_wst.empty() ) return {};

    const int l_required = ::WideCharToMultiByte(
        CP_UTF8,
        0,
        i_wst.c_str(),
        static_cast<int>( i_wst.size() ),
        nullptr,
        0,
        nullptr,
        nullptr );

    if( l_required <= 0 ) return {};

    std::string l_out( static_cast<size_t>( l_required ), '\0' );
    ::WideCharToMultiByte(
        CP_UTF8,
        0,
        i_wst.c_str(),
        static_cast<int>( i_wst.size() ),
        l_out.data(),
        l_required,
        nullptr,
        nullptr );

    return l_out;
}

std::string CResourceUtility::BytesToHex( const BYTE* i_p, size_t i_len )
{
    static constexpr char kHex[] = "0123456789ABCDEF";
    std::string s;
    s.reserve( i_len * 2 + 2 );
    s += "0x";
    if( !i_p || i_len == 0 ) return s;

    for( size_t i = 0; i < i_len; ++i )
    {
        const BYTE b = i_p[i];
        s += kHex[( b >> 4 ) & 0x0F];
        s += kHex[b & 0x0F];
    }
    return s;
}

LPBYTE CResourceUtility::AlignDword( LPBYTE i_pData )
{
    auto l_pData = reinterpret_cast<std::uintptr_t>( i_pData );
    l_pData = ( l_pData + 3u ) & ~std::uintptr_t{ 3u };   // 4ÉoÉCÉgã´äEÇ÷êÿÇËè„Ç∞
    return reinterpret_cast<LPBYTE>( l_pData );
}

std::string CResourceUtility::WideToUtf8_( const std::wstring& w )
{
    if( w.empty() ) return {};
    int n = ::WideCharToMultiByte( CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr );
    if( n <= 0 ) return {};
    std::string s( (size_t)n, '\0' );
    ::WideCharToMultiByte( CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr );
    return s;
}

std::wstring CResourceUtility::Utf8ToWide_( const std::string& s )
{
    if( s.empty() ) return {};
    int n = ::MultiByteToWideChar( CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0 );
    if( n <= 0 ) return {};
    std::wstring w( (size_t)n, L'\0' );
    ::MultiByteToWideChar( CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n );
    return w;
}

bool CResourceUtility::ParseU64DecOrHex_( std::string_view sv, std::uint64_t& out )
{
    while( !sv.empty() && std::isspace( (unsigned char)sv.front() ) ) sv.remove_prefix( 1 );
    while( !sv.empty() && std::isspace( (unsigned char)sv.back() ) )  sv.remove_suffix( 1 );
    if( sv.empty() ) return false;

    int base = 10;
    if( sv.size() >= 2 && sv[0] == '0' && ( sv[1] == 'x' || sv[1] == 'X' ) )
    {
        base = 16;
        sv.remove_prefix( 2 );
    }

    if( sv.empty() ) return false;

    std::uint64_t v = 0;
    auto* first = sv.data();
    auto* last = sv.data() + sv.size();
    auto [ptr, ec] = std::from_chars( first, last, v, base );
    if( ec != std::errc{} || ptr != last ) return false;

    out = v;
    return true;
}

bool CResourceUtility::HexToBytes_( const std::string& s, std::vector<std::uint8_t>& out )
{
    std::string_view sv( s );
    while( !sv.empty() && std::isspace( (unsigned char)sv.front() ) ) sv.remove_prefix( 1 );
    while( !sv.empty() && std::isspace( (unsigned char)sv.back() ) )  sv.remove_suffix( 1 );

    if( sv.size() >= 2 && sv[0] == '0' && ( sv[1] == 'x' || sv[1] == 'X' ) )
        sv.remove_prefix( 2 );

    if( sv.empty() )
    {
        out.clear();
        return true;
    }

    if( ( sv.size() % 2 ) != 0 ) return false;

    auto hexval = []( char c )->int {
        if( '0' <= c && c <= '9' ) return c - '0';
        if( 'a' <= c && c <= 'f' ) return 10 + ( c - 'a' );
        if( 'A' <= c && c <= 'F' ) return 10 + ( c - 'A' );
        return -1;
        };

    std::vector<std::uint8_t> bytes;
    bytes.reserve( sv.size() / 2 );

    for( size_t i = 0; i < sv.size(); i += 2 )
    {
        int hi = hexval( sv[i] );
        int lo = hexval( sv[i + 1] );
        if( hi < 0 || lo < 0 ) return false;
        bytes.push_back( (std::uint8_t)( ( hi << 4 ) | lo ) );
    }

    out = std::move( bytes );
    return true;
}

