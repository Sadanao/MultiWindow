#include "CResourceDialog.h"
#include <fstream>

bool CResourceDialog::LoadResource( HINSTANCE i_hInstance, const std::wstring& i_wstDlgName )
{
    m_DlgData.free();
    return this->LoadResource( i_hInstance, i_wstDlgName, m_DlgData );
}

bool CResourceDialog::LoadResource( HINSTANCE i_hInstance, const std::wstring& i_wstDlgName, DLGDATA& o_DlgData )
{
    o_DlgData.free();
    o_DlgData.wstDlgID = i_wstDlgName;

    HRSRC l_hResource = ::FindResourceW( i_hInstance, i_wstDlgName.c_str(), RT_DIALOG );
    if( !l_hResource ) return false;

    HGLOBAL l_hResData = ::LoadResource( i_hInstance, l_hResource );
    if( !l_hResData ) return false;

    LPBYTE l_lpbtResData = reinterpret_cast<LPBYTE>( ::LockResource( l_hResData ) );
    if( !l_lpbtResData ) return false;

    LPBYTE l_lpbtCur = l_lpbtResData;
    this->GetResData( l_lpbtCur, o_DlgData );

    // FreeResource / UnlockResource は Win32 では不要です。
    return true;
}

void CResourceDialog::SaveResourceData( nlohmann::json& io_root ) const
{
    const std::string l_dlgKey = WideToUtf8( m_DlgData.wstDlgID );
    if( l_dlgKey.empty() ) return;

    const bool l_isExtDlg = ( m_DlgData.wSignature == 0xFFFF );

    nlohmann::json l_jDlg;

    l_jDlg["wstDlgID"] = l_dlgKey;
    l_jDlg["isExtended"] = l_isExtDlg;

    l_jDlg["wDlgVer"] = m_DlgData.wDlgVer;
    l_jDlg["wSignature"] = m_DlgData.wSignature;
    l_jDlg["dwHelpID"] = m_DlgData.dwHelpID;

    l_jDlg["dwStyle"] = m_DlgData.dwStyle;
    l_jDlg["dwStyleHex"] = ToHex<std::uint32_t>( m_DlgData.dwStyle, 8 );

    l_jDlg["dwExtStyle"] = m_DlgData.dwExtStyle;
    l_jDlg["dwExtStyleHex"] = ToHex<std::uint32_t>( m_DlgData.dwExtStyle, 8 );

    l_jDlg["wItemCnt"] = m_DlgData.wItemCnt;

    l_jDlg["rect"] = {
        {"x", m_DlgData.sX},
        {"y", m_DlgData.sY},
        {"cx", m_DlgData.sCx},
        {"cy", m_DlgData.sCy},
    };

    // Menu
    {
        nlohmann::json j;
        j["flag"] = m_DlgData.wMenuFlg;
        if( m_DlgData.wMenuFlg == 0x0000 )
        {
            j["type"] = "none";
        }
        else if( m_DlgData.wMenuFlg == 0xFFFF )
        {
            j["type"] = "id";
            j["id"] = m_DlgData.wMenuID;
        }
        else
        {
            j["type"] = "name";
            j["name"] = WideToUtf8( m_DlgData.wstMenuName );
        }
        l_jDlg["menu"] = std::move( j );
    }

    // Class
    {
        nlohmann::json j;
        j["flag"] = m_DlgData.wClassFlg;
        if( m_DlgData.wClassFlg == 0x0000 )
        {
            j["type"] = "default";
        }
        else if( m_DlgData.wClassFlg == 0xFFFF )
        {
            j["type"] = "id";
            j["id"] = m_DlgData.wClassID;
        }
        else
        {
            j["type"] = "name";
            j["name"] = WideToUtf8( m_DlgData.wstClassName );
        }
        l_jDlg["class"] = std::move( j );
    }

    l_jDlg["title"] = WideToUtf8( m_DlgData.wstTitle );

    // Font
    {
        nlohmann::json j;
        j["wFontSize"] = m_DlgData.wFontSize;
        j["wstFontName"] = WideToUtf8( m_DlgData.wstFontName );
        if( l_isExtDlg )
        {
            j["wWeight"] = m_DlgData.wWeight;
            j["btItalic"] = m_DlgData.btItalic;
            j["btCharset"] = m_DlgData.btCharset;
        }
        l_jDlg["font"] = std::move( j );
    }

    // Items
    nlohmann::json l_items = nlohmann::json::array();
    for( size_t i = 0; i < m_DlgData.vItems.size(); ++i )
    {
        const DLGITEMDATA& it = m_DlgData.vItems[i];

        nlohmann::json j;
        j["index"] = i;

        if( l_isExtDlg ) j["dwHelpID"] = it.dwHelpID;

        j["dwStyle"] = it.dwStyle;
        j["dwStyleHex"] = ToHex<std::uint32_t>( it.dwStyle, 8 );

        j["dwExtStyle"] = it.dwExtStyle;
        j["dwExtStyleHex"] = ToHex<std::uint32_t>( it.dwExtStyle, 8 );

        j["rect"] = {
            {"x", it.sX},
            {"y", it.sY},
            {"cx", it.sCx},
            {"cy", it.sCy},
        };

        j["wID"] = it.wID;

        // item class
        {
            nlohmann::json jc;
            jc["flag"] = it.wClassFlg;
            if( it.wClassFlg == 0xFFFF )
            {
                jc["type"] = "id";
                jc["id"] = it.wClassID;
            }
            else
            {
                jc["type"] = "name_or_default";
                jc["name"] = WideToUtf8( it.wstClassName );
            }
            j["class"] = std::move( jc );
        }

        // item title
        {
            nlohmann::json jt;
            jt["flag"] = it.wTitleFlg;
            if( it.wTitleFlg == 0xFFFF )
            {
                jt["type"] = "ordinal";
                jt["ordinal"] = it.wOrdVal;
            }
            else
            {
                jt["type"] = "text";
                jt["text"] = WideToUtf8( it.wstTitle );
            }
            j["title"] = std::move( jt );
        }

        // extra data
        j["wExtCnt"] = it.wExtCnt;
        if( it.wExtCnt != 0 && it.lpbtExtDat != nullptr )
        {
            size_t extSize = 0;
            if( l_isExtDlg )
            {
                extSize = static_cast<size_t>( it.wExtCnt );
            }
            else
            {
                if( it.wExtCnt >= sizeof( it.wExtCnt ) )
                    extSize = static_cast<size_t>( it.wExtCnt - sizeof( it.wExtCnt ) );
            }

            j["extSize"] = extSize;
            j["extDataHex"] = BytesToHex( it.lpbtExtDat, extSize );
        }

        l_items.push_back( std::move( j ) );
    }

    l_jDlg["items"] = std::move( l_items );

    // ルートキーは DLGDATA::wstDlgID
    io_root[l_dlgKey] = std::move( l_jDlg );
}
void CResourceDialog::GetResData( LPBYTE& i_lpbtData, DLGDATA& o_DlgDat )
{
    WORD l_wTmp[2];

    // 冒頭のWORD×2をチェック(ダイアログバージョン、シグネチャ)
    this->CopyDataToVariable( &l_wTmp, i_lpbtData, sizeof( l_wTmp ), false );

    // シグネチャが0xFFFFの場合
    if( l_wTmp[1] == 0xFFFF )
    {
        // ダイアログバージョンコピー
        this->CopyDataToVariable( &o_DlgDat.wDlgVer, i_lpbtData, sizeof( o_DlgDat.wDlgVer ) );
        // シグネチャをコピー
        this->CopyDataToVariable( &o_DlgDat.wSignature, i_lpbtData, sizeof( o_DlgDat.wSignature ) );
        // ヘルプIDをコピー
        this->CopyDataToVariable( &o_DlgDat.dwHelpID, i_lpbtData, sizeof( o_DlgDat.dwHelpID ) );
    }
    // 拡張ダイアログの場合、拡張スタイルが先に来る
    if( o_DlgDat.wSignature == 0xFFFF )
    {
        // 拡張スタイルをコピー
        this->CopyDataToVariable( &o_DlgDat.dwExtStyle, i_lpbtData, sizeof( o_DlgDat.dwExtStyle ) );
        // スタイルをコピー
        this->CopyDataToVariable( &o_DlgDat.dwStyle, i_lpbtData, sizeof( o_DlgDat.dwStyle ) );
    }
    // 標準ダイアログの場合
    else
    {
        // スタイルをコピー
        this->CopyDataToVariable( &o_DlgDat.dwStyle, i_lpbtData, sizeof( o_DlgDat.dwStyle ) );
        // 拡張スタイルをコピー
        this->CopyDataToVariable( &o_DlgDat.dwExtStyle, i_lpbtData, sizeof( o_DlgDat.dwExtStyle ) );
    }
    // アイテム数をコピー
    this->CopyDataToVariable( &o_DlgDat.wItemCnt, i_lpbtData, sizeof( o_DlgDat.wItemCnt ) );
    // X座標をコピー
    this->CopyDataToVariable( &o_DlgDat.sX, i_lpbtData, sizeof( o_DlgDat.sX ) );
    // Y座標をコピー
    this->CopyDataToVariable( &o_DlgDat.sY, i_lpbtData, sizeof( o_DlgDat.sY ) );
    // 幅をコピー
    this->CopyDataToVariable( &o_DlgDat.sCx, i_lpbtData, sizeof( o_DlgDat.sCx ) );
    // 高さをコピー
    this->CopyDataToVariable( &o_DlgDat.sCy, i_lpbtData, sizeof( o_DlgDat.sCy ) );

    // メニューフラグをコピー
    this->CopyDataToVariable( &o_DlgDat.wMenuFlg, i_lpbtData, sizeof( o_DlgDat.wMenuFlg ), false );
    // メニューフラグが0x0000、0xFFFFで無い場合メニュー名をセット
    if( o_DlgDat.wMenuFlg != 0x0000 && o_DlgDat.wMenuFlg != 0xFFFF )
        this->CopyStringToVariable( o_DlgDat.wstMenuName, i_lpbtData );
    // メニューフラグが0x0000 or 0xFFFFだった場合
    else
    {
        // メニューフラグ分移動
        i_lpbtData += sizeof( o_DlgDat.wMenuFlg );
        // メニューフラグが0xFFFFだった場合メニューIDをコピー
        if( o_DlgDat.wMenuFlg == 0xFFFF )
            this->CopyDataToVariable( &o_DlgDat.wMenuID, i_lpbtData, sizeof( o_DlgDat.wMenuID ) );
    }

    // クラスフラグをコピー
    this->CopyDataToVariable( &o_DlgDat.wClassFlg, i_lpbtData, sizeof( o_DlgDat.wClassFlg ), false );
    // クラスフラグが0x0000、0xFFFFで無い場合クラス名をセット
    if( o_DlgDat.wClassFlg != 0x0000 && o_DlgDat.wClassFlg != 0xFFFF )
        this->CopyStringToVariable( o_DlgDat.wstClassName, i_lpbtData );
    // クラスフラグが0x0000 or 0xFFFFだった場合
    else
    {
        // フラグ分移動
        i_lpbtData += sizeof( o_DlgDat.wClassFlg );
        // クラスフラグが0xFFFFだった場合クラスIDをコピー
        if( o_DlgDat.wClassFlg == 0xFFFF )
            this->CopyDataToVariable( &o_DlgDat.wClassID, i_lpbtData, sizeof( o_DlgDat.wClassID ) );
    }

    // ダイアログタイトルをセット
    this->CopyStringToVariable( o_DlgDat.wstTitle, i_lpbtData );

    // フォントの定義が有る場合
    if( o_DlgDat.dwStyle & DS_SETFONT
        || ( o_DlgDat.wSignature == 0xFFFF && o_DlgDat.dwStyle & DS_SHELLFONT ) )
    {
        // フォントのポイントサイズをコピー
        this->CopyDataToVariable( &o_DlgDat.wFontSize, i_lpbtData, sizeof( o_DlgDat.wFontSize ) );
        // 拡張ダイアログの場合
        if( o_DlgDat.wSignature == 0xFFFF )
        {
            // フォントの太さをコピー
            this->CopyDataToVariable( &o_DlgDat.wWeight, i_lpbtData, sizeof( o_DlgDat.wWeight ) );
            // フォントのイタリックモードをコピー
            this->CopyDataToVariable( &o_DlgDat.btItalic, i_lpbtData, sizeof( o_DlgDat.btItalic ) );
            // フォントのキャラクターセットをコピー
            this->CopyDataToVariable( &o_DlgDat.btCharset, i_lpbtData, sizeof( o_DlgDat.btCharset ) );
        }
        // フォント名をコピー
        this->CopyStringToVariable( o_DlgDat.wstFontName, i_lpbtData );
    }

    DLGITEMDATA l_DlgItem;
    for( UINT i = 0; i < o_DlgDat.wItemCnt; i++ )
    {
        l_DlgItem.clear();
        l_DlgItem.lpbtExtDat = NULL;
        this->GetItemResData( o_DlgDat.wSignature, i_lpbtData, l_DlgItem );
        o_DlgDat.vItems.push_back( l_DlgItem );
    }
}

void CResourceDialog::GetItemResData( WORD i_wSign, LPBYTE& i_lpbtData, DLGITEMDATA& o_ItemDat )
{
    WORD l_wFlg;

    // ポインタをDWORD区切りに合わせる
    // i_lpbtData = LPBYTE( ( (DWORD)i_lpbtData + 3 ) & ~3 );
    i_lpbtData = this->AlignDword( i_lpbtData );

    // 拡張ダイアログの場合
    if( i_wSign == 0xFFFF )
    {
        // ヘルプIDをコピー
        this->CopyDataToVariable( &o_ItemDat.dwHelpID, i_lpbtData, sizeof( o_ItemDat.dwHelpID ) );
        // 拡張スタイルを先にコピー
        this->CopyDataToVariable( &o_ItemDat.dwExtStyle, i_lpbtData, sizeof( o_ItemDat.dwExtStyle ) );
        // スタイルをコピー
        this->CopyDataToVariable( &o_ItemDat.dwStyle, i_lpbtData, sizeof( o_ItemDat.dwStyle ) );
    }
    // 標準ダイアログの場合
    else
    {
        // スタイルを先にコピー
        this->CopyDataToVariable( &o_ItemDat.dwStyle, i_lpbtData, sizeof( o_ItemDat.dwStyle ) );
        // 拡張スタイルをコピー
        this->CopyDataToVariable( &o_ItemDat.dwExtStyle, i_lpbtData, sizeof( o_ItemDat.dwExtStyle ) );
    }
    // X座標をコピー
    this->CopyDataToVariable( &o_ItemDat.sX, i_lpbtData, sizeof( o_ItemDat.sX ) );
    // Y座標をコピー
    this->CopyDataToVariable( &o_ItemDat.sY, i_lpbtData, sizeof( o_ItemDat.sY ) );
    // 幅をコピー
    this->CopyDataToVariable( &o_ItemDat.sCx, i_lpbtData, sizeof( o_ItemDat.sCx ) );
    // 高さをコピー
    this->CopyDataToVariable( &o_ItemDat.sCy, i_lpbtData, sizeof( o_ItemDat.sCy ) );
    // コントロールIDをコピー
    this->CopyDataToVariable( &o_ItemDat.wID, i_lpbtData, sizeof( o_ItemDat.wID ) );

    // ポインタをDWORD区切りに合わせる
    if( i_wSign == 0xFFFF )
        i_lpbtData = this->AlignDword( i_lpbtData );

    // クラスの定義方法を確認する為に最初のWORDデータを取得(ポインタ移動無し)
    this->CopyDataToVariable( &l_wFlg, i_lpbtData, sizeof( l_wFlg ), false );
    // 最初のWORDデータが0xFFFFだった場合
    if( l_wFlg == 0xFFFF )
    {
        // フラグを保存
        o_ItemDat.wClassFlg = l_wFlg;
        // ポインタをフラグ分移動
        i_lpbtData += sizeof( l_wFlg );
        // クラスはID定義型の為、IDデータをコピー
        this->CopyDataToVariable( &o_ItemDat.wClassID, i_lpbtData, sizeof( o_ItemDat.wClassID ) );
    }
    // 0xFFFFでない場合はクラス名が定義されている(0x0000の場合も共通)
    else this->CopyStringToVariable( o_ItemDat.wstClassName, i_lpbtData );
    // タイトルの定義方法を確認する為に最初のWORDデータを取得(ポインタ移動無し)
    this->CopyDataToVariable( &l_wFlg, i_lpbtData, sizeof( l_wFlg ), false );
    // 最初のWORDデータが0xFFFFだった場合
    if( l_wFlg == 0xFFFF )
    {
        // フラグを保存
        o_ItemDat.wTitleFlg = l_wFlg;
        // ポインタをフラグ分移動
        i_lpbtData += sizeof( l_wFlg );
        // イメージコントロール等に付けるアイコンID等をコピー
        this->CopyDataToVariable( &o_ItemDat.wOrdVal, i_lpbtData, sizeof( o_ItemDat.wOrdVal ) );
    }
    // 0xFFFF以外はコントロールのテキストデータとしてコピー
    else this->CopyStringToVariable( o_ItemDat.wstTitle, i_lpbtData );
    // このコントロールに追加データが有るかを示す最初のWORDデータを取得
    this->CopyDataToVariable( &o_ItemDat.wExtCnt, i_lpbtData, sizeof( o_ItemDat.wExtCnt ) );
    // このWORDデータを含む追加データのサイズが定義されている場合
    if( o_ItemDat.wExtCnt )
    {
        // 拡張ダイアログの場合
        if( i_wSign == 0xFFFF )
        {
            // データコピー用メモリーを確保
            o_ItemDat.lpbtExtDat = new BYTE[o_ItemDat.wExtCnt];
            // データをコピー
            this->CopyDataToVariable( o_ItemDat.lpbtExtDat, i_lpbtData, o_ItemDat.wExtCnt );
        }
        else
        {
            // データコピー用メモリーを確保
            o_ItemDat.lpbtExtDat = new BYTE[o_ItemDat.wExtCnt - sizeof( o_ItemDat.wExtCnt )];
            // データをコピー
            this->CopyDataToVariable( o_ItemDat.lpbtExtDat,
                                i_lpbtData, o_ItemDat.wExtCnt - sizeof( o_ItemDat.wExtCnt ) );
        }

    }
}

DWORD CResourceDialog::CalcDlgItemTmpSize( WORD i_wSign, DLGITEMDATA i_ItemDat )
{
    DWORD l_dwSize;

    l_dwSize = 0;
    if( i_wSign == 0xFFFF ) l_dwSize += sizeof( i_ItemDat.dwHelpID );

    l_dwSize += sizeof( i_ItemDat.dwStyle );
    l_dwSize += sizeof( i_ItemDat.dwExtStyle );
    l_dwSize += sizeof( i_ItemDat.sX );
    l_dwSize += sizeof( i_ItemDat.sY );
    l_dwSize += sizeof( i_ItemDat.sCx );
    l_dwSize += sizeof( i_ItemDat.sCy );
    l_dwSize += sizeof( i_ItemDat.wID );
    // DWORD区切りに合わせる
    if( i_wSign == 0xFFFF ) l_dwSize += sizeof( DWORD ) - ( l_dwSize % sizeof( DWORD ) );
    // 最初のWORDデータが0xFFFFだった場合
    if( i_ItemDat.wClassFlg == 0xFFFF )
        l_dwSize += sizeof( i_ItemDat.wClassFlg ) + sizeof( i_ItemDat.wClassID );
    else l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_ItemDat.wstClassName.size() + 1 ) );
    // 最初のWORDデータが0xFFFFだった場合
    if( i_ItemDat.wTitleFlg == 0xFFFF )
        l_dwSize += sizeof( i_ItemDat.wTitleFlg ) + sizeof( i_ItemDat.wOrdVal );
    else l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_ItemDat.wstTitle.size() + 1 ) );

    l_dwSize += sizeof( i_ItemDat.wExtCnt );
    if( i_ItemDat.wExtCnt )
    {
        if( i_wSign == 0xFFFF ) l_dwSize += i_ItemDat.wExtCnt;
        else l_dwSize += i_ItemDat.wExtCnt - sizeof( i_ItemDat.wExtCnt );
    }
    return l_dwSize;
}

DWORD CResourceDialog::CalcDlgTmpSize( DLGDATA i_DlgDat )
{
    DWORD l_dwSize;

    l_dwSize = 0;
    if( i_DlgDat.wSignature == 0xFFFF )
    {
        l_dwSize += sizeof( i_DlgDat.wDlgVer );
        l_dwSize += sizeof( i_DlgDat.wSignature );
        l_dwSize += sizeof( i_DlgDat.dwHelpID );
    }

    l_dwSize += sizeof( i_DlgDat.dwStyle );
    l_dwSize += sizeof( i_DlgDat.dwExtStyle );
    l_dwSize += sizeof( i_DlgDat.wItemCnt );
    l_dwSize += sizeof( i_DlgDat.sX );
    l_dwSize += sizeof( i_DlgDat.sY );
    l_dwSize += sizeof( i_DlgDat.sCx );
    l_dwSize += sizeof( i_DlgDat.sCy );

    if( i_DlgDat.wMenuFlg == 0xFFFF )
        l_dwSize += sizeof( i_DlgDat.wMenuFlg ) + sizeof( i_DlgDat.wMenuID );
    else l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_DlgDat.wstMenuName.size() + 1 ) );
    if( i_DlgDat.wClassFlg == 0xFFFF )
        l_dwSize += sizeof( i_DlgDat.wClassFlg ) + sizeof( i_DlgDat.wClassID );
    else l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_DlgDat.wstClassName.size() + 1 ) );

    l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_DlgDat.wstTitle.size() + 1 ) );
    if( i_DlgDat.dwStyle & DS_SETFONT
        || ( i_DlgDat.wSignature == 0xFFFF && i_DlgDat.dwStyle & DS_SHELLFONT ) )
    {
        l_dwSize += sizeof( i_DlgDat.wFontSize );
        l_dwSize += (DWORD)( sizeof( WCHAR ) * ( i_DlgDat.wstFontName.size() + 1 ) );
        if( i_DlgDat.wSignature == 0xFFFF )
        {
            l_dwSize += sizeof( i_DlgDat.wWeight );
            l_dwSize += sizeof( i_DlgDat.btItalic );
            l_dwSize += sizeof( i_DlgDat.btCharset );
        }
    }

    for( UINT i = 0; i < i_DlgDat.vItems.size(); i++ )
    {
        l_dwSize += sizeof( DWORD ) - ( l_dwSize % sizeof( DWORD ) );
        l_dwSize += this->CalcDlgItemTmpSize( i_DlgDat.wSignature, i_DlgDat.vItems[i] );
    }
    return l_dwSize;
}

void CResourceDialog::CreateDlgItemTemplate( WORD i_wSign, DLGITEMDATA i_ItemDat, LPBYTE& o_lpbtData )
{
    // ポインタをDWORD区切りに合わせる
    o_lpbtData = this->AlignDword( o_lpbtData );

    if( i_wSign == 0xFFFF )
    {
        CopyVariableToData( o_lpbtData, &i_ItemDat.dwHelpID, sizeof( i_ItemDat.dwHelpID ) );
        CopyVariableToData( o_lpbtData, &i_ItemDat.dwExtStyle, sizeof( i_ItemDat.dwExtStyle ) );
        CopyVariableToData( o_lpbtData, &i_ItemDat.dwStyle, sizeof( i_ItemDat.dwStyle ) );
    }
    else
    {
        CopyVariableToData( o_lpbtData, &i_ItemDat.dwStyle, sizeof( i_ItemDat.dwStyle ) );
        CopyVariableToData( o_lpbtData, &i_ItemDat.dwExtStyle, sizeof( i_ItemDat.dwExtStyle ) );
    }

    CopyVariableToData( o_lpbtData, &i_ItemDat.sX, sizeof( i_ItemDat.sX ) );
    CopyVariableToData( o_lpbtData, &i_ItemDat.sY, sizeof( i_ItemDat.sY ) );
    CopyVariableToData( o_lpbtData, &i_ItemDat.sCx, sizeof( i_ItemDat.sCx ) );
    CopyVariableToData( o_lpbtData, &i_ItemDat.sCy, sizeof( i_ItemDat.sCy ) );
    CopyVariableToData( o_lpbtData, &i_ItemDat.wID, sizeof( i_ItemDat.wID ) );
    // ポインタをDWORD区切りに合わせる
    if( i_wSign == 0xFFFF ) o_lpbtData = this->AlignDword( o_lpbtData );

    if( i_ItemDat.wClassFlg == 0xFFFF )
    {
        CopyVariableToData( o_lpbtData, &i_ItemDat.wClassFlg, sizeof( i_ItemDat.wClassFlg ) );
        CopyVariableToData( o_lpbtData, &i_ItemDat.wClassID, sizeof( i_ItemDat.wClassID ) );
    }
    else CopyVariableToString( o_lpbtData, i_ItemDat.wstClassName );

    if( i_ItemDat.wTitleFlg == 0xFFFF )
    {
        CopyVariableToData( o_lpbtData, &i_ItemDat.wTitleFlg, sizeof( i_ItemDat.wTitleFlg ) );
        CopyVariableToData( o_lpbtData, &i_ItemDat.wOrdVal, sizeof( i_ItemDat.wOrdVal ) );
    }
    else CopyVariableToString( o_lpbtData, i_ItemDat.wstTitle );

    CopyVariableToData( o_lpbtData, &i_ItemDat.wExtCnt, sizeof( i_ItemDat.wExtCnt ) );
    if( i_ItemDat.wExtCnt && i_ItemDat.lpbtExtDat )
    {
        if( i_wSign == 0xFFFF )
            CopyVariableToData( o_lpbtData, i_ItemDat.lpbtExtDat, i_ItemDat.wExtCnt );
        else CopyVariableToData( o_lpbtData, i_ItemDat.lpbtExtDat,
                                 i_ItemDat.wExtCnt - sizeof( i_ItemDat.wExtCnt ) );
    }
}

HGLOBAL CResourceDialog::CreateDlgTemplate( DLGDATA i_DlgDat )
{
    DWORD l_dwSize = this->CalcDlgTmpSize( i_DlgDat );
    if( !l_dwSize ) return NULL;

    HGLOBAL l_hGlobal = GlobalAlloc( GPTR, l_dwSize );
    if( !l_hGlobal ) return NULL;
    LPBYTE l_lpbtData = (LPBYTE)l_hGlobal;

    if( i_DlgDat.wSignature == 0xFFFF )
    {
        CopyVariableToData( l_lpbtData, &i_DlgDat.wDlgVer, sizeof( i_DlgDat.wDlgVer ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.wSignature, sizeof( i_DlgDat.wSignature ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.dwHelpID, sizeof( i_DlgDat.dwHelpID ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.dwExtStyle, sizeof( i_DlgDat.dwExtStyle ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.dwStyle, sizeof( i_DlgDat.dwStyle ) );
    }
    else
    {
        CopyVariableToData( l_lpbtData, &i_DlgDat.dwStyle, sizeof( i_DlgDat.dwStyle ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.dwExtStyle, sizeof( i_DlgDat.dwExtStyle ) );
    }
    CopyVariableToData( l_lpbtData, &i_DlgDat.wItemCnt, sizeof( i_DlgDat.wItemCnt ) );
    CopyVariableToData( l_lpbtData, &i_DlgDat.sX, sizeof( i_DlgDat.sX ) );
    CopyVariableToData( l_lpbtData, &i_DlgDat.sY, sizeof( i_DlgDat.sY ) );
    CopyVariableToData( l_lpbtData, &i_DlgDat.sCx, sizeof( i_DlgDat.sCx ) );
    CopyVariableToData( l_lpbtData, &i_DlgDat.sCy, sizeof( i_DlgDat.sCy ) );

    if( i_DlgDat.wMenuFlg == 0xFFFF )
    {
        CopyVariableToData( l_lpbtData, &i_DlgDat.wMenuFlg, sizeof( i_DlgDat.wMenuFlg ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.wMenuID, sizeof( i_DlgDat.wMenuID ) );
    }
    else CopyVariableToString( l_lpbtData, i_DlgDat.wstMenuName );
    if( i_DlgDat.wClassFlg == 0xFFFF )
    {
        CopyVariableToData( l_lpbtData, &i_DlgDat.wClassFlg, sizeof( i_DlgDat.wClassFlg ) );
        CopyVariableToData( l_lpbtData, &i_DlgDat.wClassID, sizeof( i_DlgDat.wClassID ) );
    }
    else CopyVariableToString( l_lpbtData, i_DlgDat.wstClassName );

    CopyVariableToString( l_lpbtData, i_DlgDat.wstTitle );

    if( i_DlgDat.dwStyle & DS_SETFONT
        || ( i_DlgDat.wSignature == 0xFFFF && i_DlgDat.dwStyle & DS_SHELLFONT ) )
    {
        CopyVariableToData( l_lpbtData, &i_DlgDat.wFontSize, sizeof( i_DlgDat.wFontSize ) );
        if( i_DlgDat.wSignature == 0xFFFF )
        {
            CopyVariableToData( l_lpbtData, &i_DlgDat.wWeight, sizeof( i_DlgDat.wWeight ) );
            CopyVariableToData( l_lpbtData, &i_DlgDat.btItalic, sizeof( i_DlgDat.btItalic ) );
            CopyVariableToData( l_lpbtData, &i_DlgDat.btCharset, sizeof( i_DlgDat.btCharset ) );
        }
        CopyVariableToString( l_lpbtData, i_DlgDat.wstFontName );
    }
    for( UINT i = 0; i < i_DlgDat.vItems.size(); i++ )
    {
        this->CreateDlgItemTemplate( i_DlgDat.wSignature, i_DlgDat.vItems[i], l_lpbtData );
    }
    return l_hGlobal;
}

bool CResourceDialog::PatchFromJsonFile( const std::wstring& i_wstJsonPath )
{
    // 1) ファイル読み込み
    std::ifstream ifs( std::filesystem::path( i_wstJsonPath ), std::ios::binary );
    if( !ifs ) return false;

    nlohmann::json root;
    try
    {
        ifs >> root;
    }
    catch( ... )
    {
        return false;
    }

    // 2) ルートの決定： { "<wstDlgID>": { ... } } 形式 or { ...dlg... } 直書き形式の両対応
    const std::string key = WideToUtf8_( m_DlgData.wstDlgID );

    const nlohmann::json* pDlgObj = nullptr;

    if( root.is_object() )
    {
        if( !key.empty() && root.contains( key ) && root.at( key ).is_object() )
        {
            pDlgObj = &root.at( key );
        }
        else if( root.contains( "wstDlgID" ) ) // 直書きの可能性
        {
            pDlgObj = &root;
        }
    }

    if( !pDlgObj ) return false;

    // 3) 部分更新（JSONに書かれているものだけ）
    this->ApplyDialogPatch_( *pDlgObj );

    // 必要なら整合性：アイテム数を構造体側に合わせる（JSONに items があった時のみ）
    if( pDlgObj->contains( "items" ) && ( *pDlgObj )["items"].is_array() )
    {
        m_DlgData.wItemCnt = (WORD)m_DlgData.vItems.size();
    }

    return true;
}

HGLOBAL CResourceDialog::CreateDlgTemplate()
{
    return this->CreateDlgTemplate( m_DlgData );
}

void CResourceDialog::ApplyDialogPatch_( const nlohmann::json& i_jDlg )
{
    // ダイアログID自体は、原則「キーで決まる」ので上書きしない方が安全。
    // ただしファイルが "wstDlgID" を含む場合の補正だけ許可するなら↓を使う
    // PatchStringIf_(i_jDlg, "wstDlgID", m_DlgData.wstDlgID);

    PatchNumberIf_( i_jDlg, "wDlgVer", m_DlgData.wDlgVer );
    PatchNumberIf_( i_jDlg, "wSignature", m_DlgData.wSignature );
    PatchNumberIf_( i_jDlg, "dwHelpID", m_DlgData.dwHelpID );
    PatchNumberIf_( i_jDlg, "dwStyle", m_DlgData.dwStyle );
    PatchNumberIf_( i_jDlg, "dwExtStyle", m_DlgData.dwExtStyle );
    PatchNumberIf_( i_jDlg, "wItemCnt", m_DlgData.wItemCnt ); // items配列がある場合は後で上書きされ得る

    // rect
    if( auto it = i_jDlg.find( "rect" ); it != i_jDlg.end() && it->is_object() )
    {
        PatchNumberIf_( *it, "x", m_DlgData.sX );
        PatchNumberIf_( *it, "y", m_DlgData.sY );
        PatchNumberIf_( *it, "cx", m_DlgData.sCx );
        PatchNumberIf_( *it, "cy", m_DlgData.sCy );
    }

    // title
    PatchStringIf_( i_jDlg, "title", m_DlgData.wstTitle );

    // menu
    if( auto it = i_jDlg.find( "menu" ); it != i_jDlg.end() && it->is_object() )
    {
        // typeベースで扱う（Save出力と整合）
        if( auto t = it->find( "type" ); t != it->end() && t->is_string() )
        {
            const std::string type = t->get<std::string>();
            if( type == "none" )
            {
                m_DlgData.wMenuFlg = 0;
                m_DlgData.wMenuID = 0;
                m_DlgData.wstMenuName.clear();
            }
            else if( type == "id" )
            {
                m_DlgData.wMenuFlg = 0xFFFF;
                PatchNumberIf_( *it, "id", m_DlgData.wMenuID );
                m_DlgData.wstMenuName.clear();
            }
            else if( type == "name" )
            {
                std::wstring name = m_DlgData.wstMenuName;
                if( auto n = it->find( "name" ); n != it->end() && n->is_string() )
                    name = Utf8ToWide_( n->get<std::string>() );

                m_DlgData.wstMenuName = name;
                m_DlgData.wMenuID = 0;
                // 0/0xFFFF以外なら「文字列」扱いなので、先頭文字を入れておく（読み出し側の互換用）
                m_DlgData.wMenuFlg = name.empty() ? 0 : (WORD)name[0];
            }
        }
        // "flag" を直接上書きしたい場合（必要なら）
        PatchNumberIf_( *it, "flag", m_DlgData.wMenuFlg );
    }

    // class
    if( auto it = i_jDlg.find( "class" ); it != i_jDlg.end() && it->is_object() )
    {
        if( auto t = it->find( "type" ); t != it->end() && t->is_string() )
        {
            const std::string type = t->get<std::string>();
            if( type == "default" )
            {
                m_DlgData.wClassFlg = 0;
                m_DlgData.wClassID = 0;
                m_DlgData.wstClassName.clear();
            }
            else if( type == "id" )
            {
                m_DlgData.wClassFlg = 0xFFFF;
                PatchNumberIf_( *it, "id", m_DlgData.wClassID );
                m_DlgData.wstClassName.clear();
            }
            else if( type == "name" )
            {
                std::wstring name = m_DlgData.wstClassName;
                if( auto n = it->find( "name" ); n != it->end() && n->is_string() )
                    name = Utf8ToWide_( n->get<std::string>() );

                m_DlgData.wstClassName = name;
                m_DlgData.wClassID = 0;
                m_DlgData.wClassFlg = name.empty() ? 0 : (WORD)name[0];
            }
        }
        PatchNumberIf_( *it, "flag", m_DlgData.wClassFlg );
    }

    // font
    if( auto it = i_jDlg.find( "font" ); it != i_jDlg.end() && it->is_object() )
    {
        PatchNumberIf_( *it, "wFontSize", m_DlgData.wFontSize );
        if( auto n = it->find( "wstFontName" ); n != it->end() && n->is_string() )
            m_DlgData.wstFontName = Utf8ToWide_( n->get<std::string>() );

        PatchNumberIf_( *it, "wWeight", m_DlgData.wWeight );
        PatchNumberIf_( *it, "btItalic", m_DlgData.btItalic );
        PatchNumberIf_( *it, "btCharset", m_DlgData.btCharset );
    }

    // items（部分更新）
    const bool isExtDlg = ( m_DlgData.wSignature == 0xFFFF );

    if( auto itItems = i_jDlg.find( "items" ); itItems != i_jDlg.end() && itItems->is_array() )
    {
        for( const auto& jItem : *itItems )
        {
            if( !jItem.is_object() ) continue;

            // 対象決定：wID優先、無ければindex
            DLGITEMDATA* pTarget = nullptr;

            if( jItem.contains( "wID" ) )
            {
                WORD wID{};
                if( GetNumberDecOrHex_( jItem.at( "wID" ), wID ) )
                    pTarget = FindItemById_( m_DlgData.vItems, wID );
            }

            if( !pTarget && jItem.contains( "index" ) )
            {
                size_t idx{};
                if( GetNumberDecOrHex_( jItem.at( "index" ), idx ) && idx < m_DlgData.vItems.size() )
                    pTarget = &m_DlgData.vItems[idx];
            }

            // 見つからない場合：追加したいなら作る（“差替えのみ”にしたいなら continue に変えてください）
            if( !pTarget && jItem.contains( "wID" ) )
            {
                WORD wID{};
                if( GetNumberDecOrHex_( jItem.at( "wID" ), wID ) )
                {
                    DLGITEMDATA newItem{};
                    newItem.wID = wID;
                    m_DlgData.vItems.push_back( newItem );
                    pTarget = &m_DlgData.vItems.back();
                }
            }

            if( !pTarget ) continue;

            this->ApplyItemPatch_( *pTarget, jItem, isExtDlg );
        }
    }
}

void CResourceDialog::ApplyItemPatch_( DLGITEMDATA& io_item, const nlohmann::json& i_jItem, bool i_isExtDlg )
{
    // 基本
    PatchNumberIf_( i_jItem, "dwHelpID", io_item.dwHelpID );
    PatchNumberIf_( i_jItem, "dwStyle", io_item.dwStyle );
    PatchNumberIf_( i_jItem, "dwExtStyle", io_item.dwExtStyle );
    PatchNumberIf_( i_jItem, "wID", io_item.wID );

    // rect
    if( auto it = i_jItem.find( "rect" ); it != i_jItem.end() && it->is_object() )
    {
        PatchNumberIf_( *it, "x", io_item.sX );
        PatchNumberIf_( *it, "y", io_item.sY );
        PatchNumberIf_( *it, "cx", io_item.sCx );
        PatchNumberIf_( *it, "cy", io_item.sCy );
    }

    // class
    if( auto it = i_jItem.find( "class" ); it != i_jItem.end() && it->is_object() )
    {
        if( auto t = it->find( "type" ); t != it->end() && t->is_string() )
        {
            const std::string type = t->get<std::string>();
            if( type == "id" )
            {
                io_item.wClassFlg = 0xFFFF;
                PatchNumberIf_( *it, "id", io_item.wClassID );
                io_item.wstClassName.clear();
            }
            else
            {
                // name_or_default
                io_item.wClassFlg = 0;
                io_item.wClassID = 0;
                if( auto n = it->find( "name" ); n != it->end() && n->is_string() )
                    io_item.wstClassName = Utf8ToWide_( n->get<std::string>() );
            }
        }
        PatchNumberIf_( *it, "flag", io_item.wClassFlg );
    }

    // title
    if( auto it = i_jItem.find( "title" ); it != i_jItem.end() && it->is_object() )
    {
        if( auto t = it->find( "type" ); t != it->end() && t->is_string() )
        {
            const std::string type = t->get<std::string>();
            if( type == "ordinal" )
            {
                io_item.wTitleFlg = 0xFFFF;
                PatchNumberIf_( *it, "ordinal", io_item.wOrdVal );
                io_item.wstTitle.clear();
            }
            else
            {
                // text
                io_item.wTitleFlg = 0;
                io_item.wOrdVal = 0;
                if( auto n = it->find( "text" ); n != it->end() && n->is_string() )
                    io_item.wstTitle = Utf8ToWide_( n->get<std::string>() );
            }
        }
        PatchNumberIf_( *it, "flag", io_item.wTitleFlg );
    }

    // extra data (extDataHex / extSize)
    // 記述がある場合だけ差替え
    if( i_jItem.contains( "extDataHex" ) || i_jItem.contains( "extSize" ) || i_jItem.contains( "wExtCnt" ) )
    {
        // 既存を破棄
        if( io_item.lpbtExtDat )
        {
            delete[] io_item.lpbtExtDat;
            io_item.lpbtExtDat = nullptr;
        }

        // wExtCntを直接指定したい場合（優先度低め）
        PatchNumberIf_( i_jItem, "wExtCnt", io_item.wExtCnt );

        // extDataHex があれば、それを優先して構築
        if( auto itHex = i_jItem.find( "extDataHex" ); itHex != i_jItem.end() && itHex->is_string() )
        {
            std::vector<std::uint8_t> bytes;
            if( HexToBytes_( itHex->get<std::string>(), bytes ) )
            {
                const size_t extSize = bytes.size();

                if( extSize == 0 )
                {
                    io_item.wExtCnt = 0;
                    return;
                }

                io_item.lpbtExtDat = new BYTE[extSize];
                memcpy( io_item.lpbtExtDat, bytes.data(), extSize );

                // 内部表現の wExtCnt は「拡張Dlgなら extSize、通常Dlgなら extSize + sizeof(WORD)」に合わせる
                if( i_isExtDlg )
                    io_item.wExtCnt = (WORD)extSize;
                else
                    io_item.wExtCnt = (WORD)( extSize + sizeof( WORD ) );
            }
            return; // extDataHexがあればここで確定
        }

        // extSizeだけ指定されている場合は確保だけして0埋め（用途次第）
        if( auto itSz = i_jItem.find( "extSize" ); itSz != i_jItem.end() )
        {
            size_t extSize{};
            if( GetNumberDecOrHex_( *itSz, extSize ) && extSize > 0 )
            {
                io_item.lpbtExtDat = new BYTE[extSize];
                memset( io_item.lpbtExtDat, 0, extSize );

                if( i_isExtDlg )
                    io_item.wExtCnt = (WORD)extSize;
                else
                    io_item.wExtCnt = (WORD)( extSize + sizeof( WORD ) );
            }
        }
    }
}

void CResourceDialog::PatchStringIf_( const nlohmann::json& obj, const char* key, std::wstring& io_value )
{
    auto it = obj.find( key );
    if( it == obj.end() || it->is_null() ) return;
    if( !it->is_string() ) return;

    io_value = Utf8ToWide_( it->get<std::string>() );
}

CResourceDialog::DLGITEMDATA* CResourceDialog::FindItemById_( std::vector<DLGITEMDATA>& items, WORD id )
{
    for( auto& it : items )
    {
        if( it.wID == id ) return &it;
    }
    return nullptr;
}
