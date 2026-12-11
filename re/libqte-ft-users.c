
############ SYMBOL FT_Init_FreeType ############

=== ref(s) to FT_Init_FreeType @ EXTERNAL:000000a3 ===

=== ref(s) to FT_Init_FreeType @ 00471530 ===
--- from 001f4198 in QFontFactoryFT::QFontFactoryFT:

/* ==== QFontFactoryFT::QFontFactoryFT @ 001f4170 ==== */

/* QFontFactoryFT::QFontFactoryFT() */

void __thiscall QFontFactoryFT::QFontFactoryFT(QFontFactoryFT *this)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_FT_Init_FreeType_005514d8;
  *(undefined **)this = PTR_vtable_0054f274 + 8;
  iVar2 = (*(code *)puVar1)(this + 4);
  if (iVar2 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x001f41cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x1348);
  return;
}

--- from 001f41fc in QFontFactoryFT::QFontFactoryFT:

/* ==== QFontFactoryFT::QFontFactoryFT @ 001f41d4 ==== */

/* QFontFactoryFT::QFontFactoryFT() */

void __thiscall QFontFactoryFT::QFontFactoryFT(QFontFactoryFT *this)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_FT_Init_FreeType_005514d8;
  *(undefined **)this = PTR_vtable_0054f274 + 8;
  iVar2 = (*(code *)puVar1)(this + 4);
  if (iVar2 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x001f4230. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x1348);
  return;
}


=== ref(s) to FT_Init_FreeType @ 00555298 ===

############ SYMBOL FT_Glyph_To_Bitmap ############

=== ref(s) to FT_Glyph_To_Bitmap @ EXTERNAL:0000006f ===

=== ref(s) to FT_Glyph_To_Bitmap @ 00471870 ===
--- from 001f46bc in QRenderedFontFT::render:

/* ==== QRenderedFontFT::render @ 001f4484 ==== */

/* QRenderedFontFT::render(QChar) */

int * QRenderedFontFT::render(int *param_1,int param_2,undefined1 *param_3)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  undefined4 unaff_s3;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int *local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  iVar3 = (*(int *)(param_2 + 8) << 6) / 10;
  iVar3 = (*(code *)PTR_FT_Set_Char_Size_0054cc6c)
                    (*(undefined4 *)(param_2 + 0x40),iVar3,iVar3,0x48,0x48);
  if (iVar3 == 0) goto LAB_001f45f0;
  iVar7 = *(int *)(param_2 + 0x40);
  if ((*(uint *)(iVar7 + 8) & 1) != 0) {
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x12f8,iVar3,*(undefined4 *)(param_2 + 8));
    goto LAB_001f45f0;
  }
  iVar10 = 0;
  if (*(int *)(iVar7 + 0x1c) < 1) {
LAB_001f45d4:
    iVar8 = *(int *)(param_2 + 8);
  }
  else {
    iVar8 = *(int *)(param_2 + 8);
    iVar12 = -1;
    iVar11 = 99;
    psVar9 = *(short **)(iVar7 + 0x20);
    do {
      iVar6 = (int)*psVar9 - iVar8 / 10;
      psVar9 = psVar9 + 8;
      if (iVar6 < 0) {
        iVar6 = -iVar6;
      }
      if (iVar6 < iVar11) {
        iVar11 = iVar6;
        iVar12 = iVar10;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 != *(int *)(iVar7 + 0x1c));
    if (-1 < iVar12) {
      psVar9 = *(short **)(iVar7 + 0x20) + iVar12 * 8;
      iVar3 = (*(code *)PTR_FT_Set_Pixel_Sizes_0054ed88)(iVar7,(int)psVar9[1],(int)*psVar9);
      if (iVar3 == 0) goto LAB_001f45f0;
      goto LAB_001f45d4;
    }
  }
  (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x12f8,iVar3,iVar8);
LAB_001f45f0:
  uVar4 = (*(code *)PTR_FT_Get_Char_Index_005504a8)
                    (*(undefined4 *)(param_2 + 0x40),CONCAT11(*param_3,param_3[1]));
  cVar1 = *(char *)(param_2 + 0xc);
  *param_1 = 0;
  param_1[1] = 0;
  if (cVar1 != '\0') {
    local_48 = 0x4000;
    local_40 = 0x10000;
    local_4c = 0x10000;
    local_44 = 0;
    (*(code *)PTR_FT_Set_Transform_0054ca48)(*(undefined4 *)(param_2 + 0x40),&local_4c,0);
  }
  iVar3 = (*(code *)PTR_FT_Load_Glyph_00550fd0)(*(undefined4 *)(param_2 + 0x40),uVar4,0);
  if (iVar3 == 0) {
    iVar3 = (*(code *)PTR_FT_Get_Glyph_0054f650)
                      (*(undefined4 *)(*(int *)(param_2 + 0x40) + 0x54),&local_68);
  }
  else {
    (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x1370,iVar3);
    iVar3 = (*(code *)PTR_FT_Get_Glyph_0054f650)
                      (*(undefined4 *)(*(int *)(param_2 + 0x40) + 0x54),&local_68);
  }
  if (iVar3 != 0) {
    (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x1384,iVar3);
  }
  piVar13 = &local_68;
  (*(code *)PTR_FT_Glyph_Get_CBox_0054a798)(local_68,1,&local_5c);
  local_64 = -local_5c;
  local_60 = -local_58;
  if (((*(uint *)(*(int *)(param_2 + 0x40) + 8) & 1) == 0) ||
     (iVar3 = (*(code *)PTR_FT_Glyph_To_Bitmap_0054e57c)
                        (piVar13,(uint)(*(char *)(param_2 + 0x38) == '\0') << 1,&local_64,1),
     iVar3 == 0)) {
    cVar1 = *(char *)(param_2 + 0xc);
  }
  else {
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x1398,iVar3);
    cVar1 = *(char *)(param_2 + 0xc);
  }
  if (cVar1 != '\0') {
    (*(code *)PTR_FT_Set_Transform_0054ca48)(*(undefined4 *)(param_2 + 0x40),0,0);
  }
  if (iVar3 == 0) {
    piVar13 = *(int **)(local_68 + 0x1c);
    iVar3 = *(int *)(local_68 + 0x24);
    local_28 = *(undefined4 *)(local_68 + 0x30);
    iVar7 = (int)piVar13 * iVar3;
    unaff_s3 = *(undefined4 *)(local_68 + 0x20);
    uVar4 = *(undefined4 *)(local_68 + 0x28);
    local_2c = *(undefined4 *)(local_68 + 0x2c);
    local_3c = piVar13;
    local_38 = unaff_s3;
    local_34 = iVar3;
    local_30 = uVar4;
    iVar10 = (*(code *)PTR_operator_new___00551d64)(iVar7);
    param_1[1] = iVar10;
    if (iVar7 == 0) {
      iVar7 = (*(code *)PTR_operator_new___00551d64)(0);
      param_1[1] = iVar7;
    }
    else {
      (*(code *)PTR_memcpy_0054b4dc)(iVar10,uVar4,iVar7);
    }
  }
  else {
    iVar7 = (*(code *)PTR_operator_new___00551d64)(0);
    param_1[1] = iVar7;
  }
  puVar5 = (undefined1 *)(*(code *)PTR_operator_new_00549ef4)(8);
  *param_1 = (int)puVar5;
  puVar5[7] = 0;
  *puVar5 = 0;
  puVar5[1] = 0;
  puVar5[2] = 0;
  puVar5[3] = 0;
  puVar5[4] = 0;
  puVar5[5] = 0;
  puVar5[6] = 0;
  iVar7 = *(int *)(*(int *)(*(int *)(param_2 + 0x40) + 0x54) + 0x20);
  if (iVar7 < 0) {
    *(char *)(*param_1 + 4) = (char)(iVar7 + 0x3f >> 6);
    iVar7 = *param_1;
    iVar10 = *(int *)(*(int *)(*(int *)(param_2 + 0x40) + 0x54) + 0x28);
  }
  else {
    *(char *)(*param_1 + 4) = (char)(iVar7 >> 6);
    iVar7 = *param_1;
    iVar10 = *(int *)(*(int *)(*(int *)(param_2 + 0x40) + 0x54) + 0x28);
  }
  if (iVar10 < 0) {
    *(char *)(iVar7 + 5) = (char)(iVar10 + 0x3f >> 6);
    iVar7 = *param_1;
    iVar10 = *(int *)(*(int *)(*(int *)(param_2 + 0x40) + 0x54) + 0x24);
  }
  else {
    *(char *)(iVar7 + 5) = (char)(iVar10 >> 6);
    iVar7 = *param_1;
    iVar10 = *(int *)(*(int *)(*(int *)(param_2 + 0x40) + 0x54) + 0x24);
  }
  iVar11 = iVar10 + 0x3f;
  if (iVar11 < 0) {
    iVar11 = iVar10 + 0x7e;
  }
  *(char *)(iVar7 + 6) = (char)(iVar11 >> 6);
  puVar2 = PTR_FT_Done_Glyph_0054b3b0;
  *(char *)*param_1 = (char)iVar3;
  *(char *)(*param_1 + 1) = (char)unaff_s3;
  *(char *)(*param_1 + 2) = (char)piVar13;
  (*(code *)puVar2)(local_68);
  return param_1;
}


=== ref(s) to FT_Glyph_To_Bitmap @ 005551c8 ===
