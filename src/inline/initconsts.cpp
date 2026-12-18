// Default values of the inlining thresholds. Each group is initialised once from the user settings,
// then every still-zero knob is given its built-in value.
struct tagINLINECONSTS {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    int field_5c;
    int field_60;
    int field_64;
    int field_68;
    int field_6c;
    int field_70;
    int field_74;
    int field_78;
    int field_7c;
    int field_80;
    int field_84;
    int field_88;
    int field_8c;
    int field_90;
    int field_94;
    int field_98;
    int field_9c;
    int field_a0;
    int field_a4;
    int field_a8;
    int field_ac;
    int field_b0;
    int field_b4;
    int field_b8;
    int field_bc;
};

extern tagINLINECONSTS InlNativeConsts;
extern tagINLINECONSTS InlNativeByteConsts;
extern tagINLINECONSTS InlWvmConsts;
extern void __fastcall InlInitUsrSetting(tagINLINECONSTS *c);

extern int g_10304dd4, g_10304dd8, g_10304de0, g_10304de4, g_10304de8;
extern int g_10304dec, g_10304df0, g_10304df4, g_10304dfc, g_10304e08;
extern int g_10304e0c, g_10304e14, g_10304e18, g_10304e1c, g_10304e20;
extern int g_10304e24, g_10304e28, g_10304e2c, g_10304e30, g_10304e34;
extern int g_10304e38, g_10304e40, g_10304e44, g_10304e48, g_10304e4c;
extern int g_10304e50, g_10304e54, g_10304e58, g_10304e5c, g_10304e60;
extern int g_10304e64, g_10304e68, g_10304e6c, g_10304e70, g_10304e74;
extern int g_10304e78, g_10304e7c, g_10304e80, g_10304e84;

extern int g_10304e94, g_10304e98, g_10304e9c, g_10304ea0, g_10304ea4;
extern int g_10304ea8, g_10304eac, g_10304eb0, g_10304eb4, g_10304ebc, g_10304ec8;
extern int g_10304ecc, g_10304ed0, g_10304ed4, g_10304ed8, g_10304edc;
extern int g_10304ee0, g_10304ee4, g_10304ee8, g_10304eec, g_10304ef0;
extern int g_10304ef4, g_10304ef8, g_10304efc, g_10304f00, g_10304f04;
extern int g_10304f08, g_10304f0c, g_10304f10;

extern int g_10304f54, g_10304f58, g_10304f60, g_10304f64, g_10304f68;
extern int g_10304f6c, g_10304f70, g_10304f74, g_10304f7c, g_10304f88;
extern int g_10304f8c, g_10304f90, g_10304f94, g_10304f98, g_10304f9c;
extern int g_10304fa0, g_10304fa4, g_10304fa8, g_10304fac, g_10304fb0;
extern int g_10304fb4, g_10304fb8, g_10304fc0, g_10304fc4, g_10304fc8;
extern int g_10304fcc, g_10304fd0;

// @ 0x100fbf30 exact
void __fastcall InlInitWvm()
{
    InlInitUsrSetting(&InlWvmConsts);
    if (!InlWvmConsts.field_0) InlWvmConsts.field_0 = 2;
    if (!g_10304dd4) g_10304dd4 = 0x15;
    if (!g_10304dd8) g_10304dd8 = 8;
    if (!g_10304de4) g_10304de4 = 10;
    if (!g_10304de8) g_10304de8 = 1;
    if (!g_10304dec) g_10304dec = 2;
    if (!g_10304df0) g_10304df0 = 2;
    if (!g_10304df4) g_10304df4 = 3;
    if (!g_10304dfc) g_10304dfc = 15;
    if (!g_10304e08) g_10304e08 = 15;
    if (!g_10304e0c) g_10304e0c = 10;
    if (!g_10304e14) g_10304e14 = -1;
    if (!g_10304e18) g_10304e18 = 2;
    if (!g_10304e1c) g_10304e1c = 8;
    if (!g_10304e28) g_10304e28 = 2;
    if (!g_10304e2c) g_10304e2c = 15;
    if (!g_10304e30) g_10304e30 = 2;
    if (!g_10304e34) g_10304e34 = 2;
    if (!g_10304e38) g_10304e38 = 4;
    if (!g_10304e40) g_10304e40 = 2;
    if (!g_10304e44) g_10304e44 = 3;
    if (!g_10304e48) g_10304e48 = 3;
    if (!g_10304e4c) g_10304e4c = 6;
    if (!g_10304e50) g_10304e50 = 4;
    if (!g_10304de0) g_10304de0 = 5;
    if (!g_10304e20) g_10304e20 = 1;
    if (!g_10304e24) g_10304e24 = 1;
    if (!g_10304e54) g_10304e54 = 0x10;
    if (!g_10304e58) g_10304e58 = 0x40;
    if (!g_10304e5c) g_10304e5c = 3;
    if (!g_10304e60) g_10304e60 = 8;
    if (!g_10304e64) g_10304e64 = 15;
    if (!g_10304e68) g_10304e68 = 0x30;
    if (!g_10304e6c) g_10304e6c = 4;
    if (!g_10304e70) g_10304e70 = 1;
    if (!g_10304e74) g_10304e74 = 1;
    if (!g_10304e78) g_10304e78 = 0xc;
    if (!g_10304e7c) g_10304e7c = 2;
    if (!g_10304e80) g_10304e80 = 1;
    if (!g_10304e84) g_10304e84 = 3;
}

// @ 0x100fd570 exact
void __fastcall InlInitNativeByte()
{
    InlInitUsrSetting(&InlNativeByteConsts);
    if (!InlNativeByteConsts.field_0) InlNativeByteConsts.field_0 = 0x20;
    if (!g_10304e94) g_10304e94 = 0x64;
    if (!g_10304e98) g_10304e98 = 0x28;
    if (!g_10304e9c) g_10304e9c = 0x40;
    if (!g_10304ebc) g_10304ebc = 0x80;
    if (!g_10304ec8) g_10304ec8 = 0x100;
    if (!g_10304ed4) g_10304ed4 = 0xfffffff4;
    if (!g_10304ed8) g_10304ed8 = 0x40;
    if (!g_10304edc) g_10304edc = 0x40;
    if (!g_10304ee0) g_10304ee0 = 8;
    if (!g_10304ee4) g_10304ee4 = 8;
    if (!g_10304eec) g_10304eec = 0x20;
    if (!g_10304ef0) g_10304ef0 = 8;
    if (!g_10304ef4) g_10304ef4 = 0x20;
    if (!g_10304ef8) g_10304ef8 = 0x20;
    if (!g_10304efc) g_10304efc = 0x3c;
    if (!g_10304f0c) g_10304f0c = 0x1e;
    if (!g_10304f10) g_10304f10 = 0xf;
    if (!g_10304ea0) g_10304ea0 = 3;
    if (!g_10304ea4) g_10304ea4 = 10;
    if (!g_10304ea8) g_10304ea8 = 1;
    if (!g_10304eac) g_10304eac = 2;
    if (!g_10304eb0) g_10304eb0 = 2;
    if (!g_10304eb4) g_10304eb4 = 3;
    if (!g_10304ecc) g_10304ecc = 10;
    if (!g_10304ed0) g_10304ed0 = 5;
    if (!g_10304ee8) g_10304ee8 = 0x14;
    if (!g_10304f00) g_10304f00 = 2;
    if (!g_10304f04) g_10304f04 = 3;
    if (!g_10304f08) g_10304f08 = 3;
}

// @ 0x100fd390 exact
void __fastcall InlInitNative()
{
    InlInitUsrSetting(&InlNativeConsts);
    if (!InlNativeConsts.field_0) InlNativeConsts.field_0 = 2;
    if (!g_10304f54) g_10304f54 = 0x14;
    if (!g_10304f58) g_10304f58 = 5;
    if (!g_10304f64) g_10304f64 = 10;
    if (!g_10304f68) g_10304f68 = 1;
    if (!g_10304f6c) g_10304f6c = 2;
    if (!g_10304f70) g_10304f70 = 2;
    if (!g_10304f74) g_10304f74 = 3;
    if (!g_10304f7c) g_10304f7c = 15;
    if (!g_10304f88) g_10304f88 = 15;
    if (!g_10304f8c) g_10304f8c = 10;
    if (!g_10304f90) g_10304f90 = 5;
    if (!g_10304f94) g_10304f94 = -1;
    if (!g_10304f98) g_10304f98 = 2;
    if (!g_10304f9c) g_10304f9c = 8;
    if (!g_10304fa8) g_10304fa8 = 0x14;
    if (!g_10304fac) g_10304fac = 15;
    if (!g_10304fb0) g_10304fb0 = 2;
    if (!g_10304fb4) g_10304fb4 = 1;
    if (!g_10304fb8) g_10304fb8 = 4;
    if (!g_10304fc0) g_10304fc0 = 2;
    if (!g_10304fc4) g_10304fc4 = 3;
    if (!g_10304fc8) g_10304fc8 = 3;
    if (!g_10304fcc) g_10304fcc = 6;
    if (!g_10304fd0) g_10304fd0 = 4;
    if (!g_10304f60) g_10304f60 = 3;
    if (!g_10304fa0) g_10304fa0 = 1;
    if (!g_10304fa4) g_10304fa4 = 1;
}
