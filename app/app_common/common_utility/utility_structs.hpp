#pragma once

enum class AxisDirection {
    xPos,
    xNeg,
    yPos,
    yNeg,
    zPos,
    zNeg,
    NONE
};

struct AxisDirections {
    AxisDirection first;
    AxisDirection second;
};

enum class TintName {
    NONE,

    // Basic Colors
    White,
    LightGray,
    DarkGray,
    Black,
    // -
    Red,
    Orange,
    Yellow,
    Green,
    Cyan,
    Azure,
    Blue,
    Purple,
    Magenta,
    // -
    Pink,
    Crimson,
    Navy,
    Beige,
    Brown,
    Evergreen,
    Olive,

    // Specific
    FineSand,
    GlassyDust,
    StoneyDust,
    CarbonDust,
    FerricDust,
    SulfurDust,
    TholinDust,
    FrozenDust,
    // - 
    LeafEvergreen,
    LeafDeciduous_Lush,
    LeafDeciduous_Dull,  // orange, autumn
    Leaf_Dead,
    LeafDry_Lush,
    LeafDry_Dull, // yellow, aspen
    LeafPalm,

    // Affect Overlay Only (if there is an overlay, otherwise tints the block when overlay UVs are all zero/default)!
    LushGrass,
    DullGrass,
    DeadGrass,
    // -
    SoftWood,
    FirmWood,
    HardWood,
};

// this is defined by the two square faces and what they are
enum class SlopeOrientation {
    yPos_xPos,  // slope with its two square faces at yPos and xPos
    yPos_xNeg,
    yPos_zPos,
    yPos_zNeg,

    yNeg_xPos,
    yNeg_xNeg,
    yNeg_zPos,
    yNeg_zNeg,

    xPos_zPos,
    xPos_zNeg,
    xNeg_zPos,
    xNeg_zNeg,
};
