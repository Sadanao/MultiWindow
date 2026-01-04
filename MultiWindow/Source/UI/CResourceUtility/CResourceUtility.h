#ifndef CRESOURCEUTILITY_H
#define CRESOURCEUTILITY_H
#include <Windows.h>
#include <string>
#include <vector>

class CResourceUtility
{
protected:
    DWORD CopyDataToVariable( LPVOID o_lpDest, LPBYTE& i_lpbtSrc, size_t i_LenInByte,
                              bool i_bMoveFlg = true );
    DWORD CopyStringToVariable( std::wstring& o_wstDest, LPBYTE& i_lpbtSrc );
    void CopyVariableToData( LPBYTE& o_lpbtDest, LPVOID i_lpSrc, size_t i_LenInByte,
                             bool i_bMoveFlg = true );
    void CopyVariableToString( LPBYTE& o_lpbtDest, std::wstring& i_wstSrc,
                               bool i_bAddNullFlg = true );
    void ConvertEscCodeToText( std::wstring i_wstSrc, std::wstring& o_wstDest );
    void ConvertTextToEscCode( std::wstring i_wstSrc, std::wstring& o_wstDest );
    void ConvertEscCodeToText( const LPWSTR i_lpwsSrc, size_t i_SrcSize,
                               LPWSTR o_lpwsDest, size_t i_DestSize );
    void ConvertTextToEscCode( const LPWSTR i_lpwsSrc, size_t i_SrcSize,
                               LPWSTR o_lpwsDest, size_t i_DestSize );
    void ConvertEscCodeToText( std::wstring i_wstSrc, LPWSTR o_lpwsDest, size_t i_DestSize );
    void ConvertTextToEscCode( std::wstring i_wstSrc, LPWSTR o_lpwsDest, size_t i_DestSize );
    void ConvertEscCodeToText( const LPWSTR i_lpwsSrc, size_t i_SrcSize, std::wstring& o_wstDest );
    void ConvertTextToEscCode( const LPWSTR i_lpwsSrc, size_t i_SrcSize, std::wstring& o_wstDest );

    static std::string WideToUtf8( const std::wstring& i_wst );
    template<typename T>
    static std::string ToHex( T i_value, int i_nibbles )
    {
        static constexpr char kHex[] = "0123456789ABCDEF";
        using U = std::make_unsigned_t<T>;
        U v = static_cast<U>( i_value );

        std::string s;
        s.reserve( static_cast<size_t>( i_nibbles ) + 2 );
        s += "0x";
        for( int i = i_nibbles - 1; i >= 0; --i )
        {
            const unsigned nib = static_cast<unsigned>( ( v >> ( i * 4 ) ) & 0x0F );
            s += kHex[nib];
        }
        return s;
    }
    static std::string BytesToHex( const BYTE* i_p, size_t i_len );
    static LPBYTE AlignDword( LPBYTE i_pData );
    static std::string WideToUtf8_( const std::wstring& w );
    static std::wstring Utf8ToWide_( const std::string& s );
    static bool ParseU64DecOrHex_( std::string_view sv, std::uint64_t& out );
    static bool HexToBytes_( const std::string& s, std::vector<std::uint8_t>& out );
};


#endif // CRESOURCEUTILITY_H

