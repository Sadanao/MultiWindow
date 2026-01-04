#ifndef CRESOURCEDIALOG_H
#define CRESOURCEDIALOG_H
#include "UI/CResourceUtility/CResourceUtility.h"
#include "Utility/json.hpp"
#include <vector>
#include <limits>

class CResourceDialog : public CResourceUtility
{
protected:

    struct DLGITEMDATA
    {
        /*--------------- DLGITEMTEMPLATEEX用データ ---------------*/
        DWORD        dwHelpID     = 0;          // ヘルプID
        /*--------------- DLGITEMTEMPLATE用データ ---------------*/
        DWORD        dwStyle      = 0;          // スタイル
        DWORD        dwExtStyle   = 0;          // 拡張スタイル
        short        sX           = 0;          // X座標    (フォントサイズ単位)
        short        sY           = 0;          // Y座標    (フォントサイズ単位)
        short        sCx          = 0;          // 幅        (フォントサイズ単位)
        short        sCy          = 0;          // 高さ        (フォントサイズ単位)
        WORD         wID          = 0;          // コントロールID
        /*--------------- クラス用データ ---------------*/
        WORD         wClassFlg    = 0;          // クラス定義モード(0x0000の場合はデフォルトクラス)
        WORD         wClassID     = 0;          // クラスID(wClassFlgが0xFFFFの場合)
        std::wstring wstClassName = {};         // クラス名(wClassFlgが0xFFFF以外の場合)
        /*--------------- タイトル用データ ---------------*/
        WORD         wTitleFlg    = 0;          // タイトル定義モード
        WORD         wOrdVal      = 0;          // アイコンID等
        std::wstring wstTitle     = {};         // タイトル文字列
        /*--------------- 追加データ用データ ---------------*/
        WORD         wExtCnt      = 0;          // 追加データバイト数
        LPBYTE       lpbtExtDat   = nullptr;    // 追加データ用ポインタ(wExtCnt含む)

        void clear()
        {
            dwHelpID = dwStyle = dwExtStyle = 0;
            sX = sY = sCx = sCy = 0;
            wID = wClassFlg = wClassID = wTitleFlg = wOrdVal = wExtCnt = 0;
            wstClassName.clear();
            wstTitle.clear();
            lpbtExtDat = nullptr;
        }
        void free()
        {
            if( lpbtExtDat ) delete[] lpbtExtDat;
            this->clear();
        }
    };

    struct DLGDATA
    {
        std::wstring             wstDlgID     = {};     // ダイアログID
        /*--------------- DLGTEMPLATEEX用追加データ ---------------*/
        WORD                     wDlgVer      = 0;      // ダイアログバージョン
        WORD                     wSignature   = 0;      // シグネチャ
        DWORD                    dwHelpID     = 0;      // ヘルプID
        /*--------------- DLGTEMPLATE用データ ---------------*/
        DWORD                    dwStyle      = 0;      // スタイル
        DWORD                    dwExtStyle   = 0;      // 拡張スタイル
        WORD                     wItemCnt     = 0;      // コントロールアイテム数
        short                    sX           = 0;      // X座標              (フォントサイズ単位)
        short                    sY           = 0;      // Y座標              (フォントサイズ単位)
        short                    sCx          = 0;      // 幅                 (フォントサイズ単位)
        short                    sCy          = 0;      // 高さ               (フォントサイズ単位)
        /*--------------- メニュー用データ ---------------*/
        WORD                     wMenuFlg     = 0;      // メニュー定義モード (0x0000の場合はメニュー無し)
        WORD                     wMenuID      = 0;      // メニューID         (wMenuFlgが0xFFFFの場合)
        std::wstring             wstMenuName  = {};     // メニュー名         (wMenuFlgが0xFFFF以外の場合)
        /*--------------- クラス用データ ---------------*/
        WORD                     wClassFlg    = 0;      // クラス定義モード   (0x0000の場合はデフォルトクラス)
        WORD                     wClassID     = 0;      // クラスID           (wClassFlgが0xFFFFの場合)
        std::wstring             wstClassName = {};     // クラス名           (wClassFlgが0xFFFF以外の場合)
        /*--------------- タイトル用データ ---------------*/
        std::wstring             wstTitle     = {};     // ダイアログのタイトル
        /*--------------- フォント用データ ---------------*/
        // フォント関連データはdwStyleにDS_SETFONTまたはDS_SHELLFONTが
        // 設定されている場合のみ存在する
        WORD                     wFontSize    = 0;      // フォントサイズ
        std::wstring             wstFontName  = {};     // フォント名
        /*--------------- DLGTEMPLATEEX用追加フォントデータ ---------------*/
        WORD                     wWeight      = 0;      // 太さ
        BYTE                     btItalic     = 0;      // イタリック
        BYTE                     btCharset    = 0;      // 文字コード値

        std::vector<DLGITEMDATA> vItems       = {};     // アイテムデータ

        void clear()
        {
            wstDlgID.clear();
            wDlgVer = wSignature = wItemCnt = wMenuFlg = wMenuID = 0;
            wClassFlg = wClassID = wFontSize = wWeight = 0;
            dwHelpID = dwStyle = dwExtStyle = 0;
            btItalic = btCharset = 0;
            sX = sY = sCx = sCy = 0;
            wstMenuName.clear();
            wstClassName.clear();
            wstTitle.clear();
            wstFontName.clear();

            for( UINT i = 0; i < vItems.size(); i++ ) vItems[i].clear();
            vItems.clear();
        }
        void free()
        {
            wstDlgID.clear();
            wDlgVer = wSignature = wItemCnt = wMenuFlg = wMenuID = 0;
            wClassFlg = wClassID = wFontSize = wWeight = 0;
            dwHelpID = dwStyle = dwExtStyle = 0;
            btItalic = btCharset = 0;
            sX = sY = sCx = sCy = 0;
            wstMenuName.clear();
            wstClassName.clear();
            wstTitle.clear();
            wstFontName.clear();

            for( UINT i = 0; i < vItems.size(); i++ ) vItems[i].free();
            vItems.clear();
        }
    };
public:
    CResourceDialog() = default;
    virtual ~CResourceDialog()
    {
        m_DlgData.free();
    }
    bool LoadResource( HINSTANCE i_hInstance, const std::wstring& i_wstDlgName );
    void SaveResourceData( nlohmann::json& io_root ) const;
    bool PatchFromJsonFile( const std::wstring& i_wstJsonPath );
    HGLOBAL CreateDlgTemplate();

protected:
    bool LoadResource( HINSTANCE i_hInstance, const std::wstring& i_wstDlgName, DLGDATA& o_DlgData );

    void GetResData( LPBYTE& i_lpbtData, DLGDATA& o_DlgDat );
    void GetItemResData( WORD i_wSign, LPBYTE& i_lpbtData, DLGITEMDATA& o_ItemDat );

    DWORD CalcDlgItemTmpSize( WORD i_wSign, DLGITEMDATA i_ItemDat );
    DWORD CalcDlgTmpSize( DLGDATA i_DlgDat );
    void CreateDlgItemTemplate( WORD i_wSign, DLGITEMDATA i_ItemDat, LPBYTE& o_lpbtData );
    HGLOBAL CreateDlgTemplate( DLGDATA i_DlgDat );

    void ApplyDialogPatch_( const nlohmann::json& i_jDlg );
    void ApplyItemPatch_( DLGITEMDATA& io_item, const nlohmann::json& i_jItem, bool i_isExtDlg );

    template<class T>
    static bool GetNumberDecOrHex_( const nlohmann::json& jv, T& out )
    {
        if( jv.is_number_unsigned() )
        {
            std::uint64_t v = jv.get<std::uint64_t>();
            if( v > (std::uint64_t)std::numeric_limits<T>::max() ) return false;
            out = (T)v;
            return true;
        }
        if( jv.is_number_integer() )
        {
            std::int64_t v = jv.get<std::int64_t>();
            if( v < (std::int64_t)std::numeric_limits<T>::min() ) return false;
            if( v > (std::int64_t)std::numeric_limits<T>::max() ) return false;
            out = (T)v;
            return true;
        }
        if( jv.is_string() )
        {
            std::uint64_t v = 0;
            if( !ParseU64DecOrHex_( jv.get<std::string>(), v ) ) return false;
            if( v > (std::uint64_t)std::numeric_limits<T>::max() ) return false;
            out = (T)v;
            return true;
        }
        return false;
    }
    template<class T>
    static void PatchNumberIf_( const nlohmann::json& obj, const char* key, T& io_value )
    {
        auto it = obj.find( key );
        if( it == obj.end() || it->is_null() ) return;

        T v{};
        if( GetNumberDecOrHex_( *it, v ) )
            io_value = v;
    }
    static void PatchStringIf_( const nlohmann::json& obj, const char* key, std::wstring& io_value );
    static CResourceDialog::DLGITEMDATA* FindItemById_( std::vector<DLGITEMDATA>& items, WORD id );
private:
    DLGDATA m_DlgData = {};

};

#endif