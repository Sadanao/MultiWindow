// CommonGeometryTypes.h

#ifndef COMMON_GEOMETRY_TYPES_H
#define COMMON_GEOMETRY_TYPES_H

/**
 * @file CommonGeometryTypes.h
 * @brief 2D / 3D 共通の幾何構造体テンプレート定義。
 *
 * - 構造体は「単体データの意味・状態」のみを扱う
 * - 他オブジェクトとの関係性判定は含めない
 */

#include <type_traits>
#include <windows.h>
#include <algorithm>
#include <cmath>

 // ============================================================================
 //  2D GEOMETRY TYPES
 // ============================================================================

 /**
  * @brief 矩形の形状（退化形を含む）
  */
enum class ERectShape
{
    Point,      ///< 点（幅0・高さ0）
    Vertical,   ///< 縦線（幅0・高さ>0）
    Horizontal, ///< 横線（幅>0・高さ0）
    Rectangle   ///< 通常矩形
};

/**
 * @brief 矩形の向き
 */
enum class ERectOrientation
{
    Normal,     ///< 正方向（left<=right && top<=bottom）
    Reversed    ///< 反転
};

/**
 * @brief 矩形の状態（形状 + 向き）
 */
struct SRectState
{
    ERectShape       shape;
    ERectOrientation orientation;
};

// ----------------------------------------------------------------------------
// PointT<T>
// ----------------------------------------------------------------------------

template<typename T>
struct PointT
{
    T x = 0;
    T y = 0;

    constexpr PointT() = default;
    constexpr PointT( T i_tX, T i_tY ) : x( i_tX ), y( i_tY ) {}

    constexpr PointT operator+( const PointT& i_tOther ) const
    {
        return { x + i_tOther.x, y + i_tOther.y };
    }

    constexpr PointT operator-( const PointT& i_tOther ) const
    {
        return { x - i_tOther.x, y - i_tOther.y };
    }

    constexpr PointT& operator+=( const PointT& i_tOther )
    {
        x += i_tOther.x; y += i_tOther.y; return *this;
    }

    constexpr PointT& operator-=( const PointT& i_tOther )
    {
        x -= i_tOther.x; y -= i_tOther.y; return *this;
    }

    // Windows API 互換（LONG のみ）

    constexpr operator POINT() const requires ( std::is_same_v<T, LONG> )
    {
        return POINT{ x, y };
    }

    POINT* AsLPPOINT() requires ( std::is_same_v<T, LONG> )
    {
        return reinterpret_cast<POINT*>( this );
    }
};

// ----------------------------------------------------------------------------
// SizeT<T>
// ----------------------------------------------------------------------------

template<typename T>
struct SizeT
{
    T w = 0;
    T h = 0;

    constexpr SizeT() = default;
    constexpr SizeT( T i_tW, T i_tH ) : w( i_tW ), h( i_tH ) {}

    constexpr bool IsEmpty() const { return ( w == 0 && h == 0 ); }

    // Windows API 互換（LONG のみ）

    constexpr operator SIZE() const requires ( std::is_same_v<T, LONG> )
    {
        return SIZE{ w, h };
    }

    SIZE* AsLPSIZE() requires ( std::is_same_v<T, LONG> )
    {
        return reinterpret_cast<SIZE*>( this );
    }
};

// ----------------------------------------------------------------------------
// RectT<T>
// ----------------------------------------------------------------------------

template<typename T>
struct RectT
{
    T left = 0;
    T top = 0;
    T right = 0;
    T bottom = 0;

    constexpr RectT() = default;
    constexpr RectT( T i_tL, T i_tT, T i_tR, T i_tB )
        : left( i_tL ), top( i_tT ), right( i_tR ), bottom( i_tB )
    {
    }

    constexpr RectT( const PointT<T>& i_tPos, const SizeT<T>& i_tSize )
        : left( i_tPos.x )
        , top( i_tPos.y )
        , right( i_tPos.x + i_tSize.w )
        , bottom( i_tPos.y + i_tSize.h )
    {
    }

    // ---- 状態取得 ----------------------------------------------------------

    constexpr ERectShape GetShape() const
    {
        if( left == right && top == bottom ) return ERectShape::Point;
        if( left == right )                  return ERectShape::Vertical;
        if( top == bottom )                 return ERectShape::Horizontal;
        return ERectShape::Rectangle;
    }

    constexpr ERectOrientation GetOrientation() const
    {
        return ( left <= right && top <= bottom )
            ? ERectOrientation::Normal
            : ERectOrientation::Reversed;
    }

    constexpr SRectState GetState() const
    {
        return { GetShape(), GetOrientation() };
    }

    // ---- 単体ユーティリティ ----------------------------------------------

    constexpr RectT Normalized() const
    {
        RectT l_tRet = *this;
        if( l_tRet.left > l_tRet.right )  std::swap( l_tRet.left, l_tRet.right );
        if( l_tRet.top > l_tRet.bottom ) std::swap( l_tRet.top, l_tRet.bottom );
        return l_tRet;
    }

    constexpr PointT<T> GetPos() const
    {
        return { left, top };
    }

    RectT SetPos( const PointT<T>& i_tPos )
    {
        SizeT<T> l_tSize = GetSize();
        left = i_tPos.x;
        top = i_tPos.y;
        right = left + l_tSize.w;
        bottom = top + l_tSize.h;
        return *this;
    }

    constexpr SizeT<T> GetSize() const
    {
        return { right - left, bottom - top };
    }

    RectT SetSize( const SizeT<T>& i_tSize )
    {
        right = left + i_tSize.w;
        bottom = top + i_tSize.h;
        return *this;
    }

    RectT MoveBy( const PointT<T>& i_tOffset )
    {
        left   += i_tOffset.x;
        top    += i_tOffset.y;
        right  += i_tOffset.x;
        bottom += i_tOffset.y;
        return *this;
    }

    RectT ResizeBy( const SizeT<T>& i_tDiff )
    {
        right  += i_tDiff.w;
        bottom += i_tDiff.h;
        return *this;
    }

    RectT Scale( const SizeT<T>& i_tDiff )
    {
        left   -= i_tDiff.w;
        top    -= i_tDiff.h;
        right  += i_tDiff.w;
        bottom += i_tDiff.h;
        return *this;
    }

    constexpr bool ContainsPoint( const PointT<T>& i_tPt ) const
    {
        return ( i_tPt.x >= left && i_tPt.x <= right &&
                 i_tPt.y >= top && i_tPt.y <= bottom );
    }

    // Windows API 互換（LONG のみ）

    constexpr RectT( RECT i_Rect ) requires ( std::is_same_v<T, LONG> )
        : left( i_Rect.left )
        , top( i_Rect.top )
        , right( i_Rect.right )
        , bottom( i_Rect.bottom )
    {
    }

    constexpr operator RECT() const requires ( std::is_same_v<T, LONG> )
    {
        return RECT{ left, top, right, bottom };
    }

    RECT* AsLPRECT() requires ( std::is_same_v<T, LONG> )
    {
        return reinterpret_cast<RECT*>( this );
    }
};

// ---- 型エイリアス ----------------------------------------------------------

using PointL = PointT<LONG>;
using PointD = PointT<double>;
using SizeL = SizeT<LONG>;
using SizeD = SizeT<double>;
using RectL = RectT<LONG>;
using RectD = RectT<double>;

// ============================================================================
//  3D GEOMETRY TYPES
// ============================================================================

template<typename T>
struct Vector3T
{
    T x = 0, y = 0, z = 0;

    constexpr Vector3T() = default;
    constexpr Vector3T( T i_tX, T i_tY, T i_tZ ) : x( i_tX ), y( i_tY ), z( i_tZ ) {}

    constexpr Vector3T operator+( const Vector3T& i_tO ) const
    {
        return { x + i_tO.x, y + i_tO.y, z + i_tO.z };
    }

    constexpr Vector3T operator-( const Vector3T& i_tO ) const
    {
        return { x - i_tO.x, y - i_tO.y, z - i_tO.z };
    }

    double Length() const
    {
        return std::sqrt(
            static_cast<double>( x * x + y * y + z * z ) );
    }

    Vector3T Normalized() const requires ( std::is_floating_point_v<T> )
    {
        double l_dLen = Length();
        if( l_dLen == 0.0 ) return *this;
        T l_tInv = static_cast<T>( 1.0 / l_dLen );
        return { x * l_tInv, y * l_tInv, z * l_tInv };
    }
};

template<typename T>
struct Rotation3T
{
    T yaw = 0;   ///< Degree
    T pitch = 0;
    T roll = 0;

    constexpr Rotation3T() = default;
    constexpr Rotation3T( T i_tYaw, T i_tPitch, T i_tRoll )
        : yaw( i_tYaw ), pitch( i_tPitch ), roll( i_tRoll )
    {
    }
};

template<typename T>
struct TransformT
{
    Vector3T<T>   position;
    Rotation3T<T> rotation;

    constexpr TransformT() = default;
    constexpr TransformT(
        T i_tX, T i_tY, T i_tZ,
        T i_tYaw, T i_tPitch, T i_tRoll )
        : position( i_tX, i_tY, i_tZ )
        , rotation( i_tYaw, i_tPitch, i_tRoll )
    {
    }
};

using Vector3L = Vector3T<LONG>;
using Vector3D = Vector3T<double>;
using Rotation3L = Rotation3T<LONG>;
using Rotation3D = Rotation3T<double>;
using TransformL = TransformT<LONG>;
using TransformD = TransformT<double>;

#endif // COMMON_GEOMETRY_TYPES_H
