
############ SYMBOL __np1000_ghy_gbk_to_ucs ############

=== ref(s) to __np1000_ghy_gbk_to_ucs @ 004baf60 ===

############ SYMBOL nm_str_bin ############

=== ref(s) to nm_str_bin @ 0012a138 ===
--- from 0012a204 in isDirByOrgName:

/* ==== isDirByOrgName @ 0012a1e0 ==== */

/* isDirByOrgName(char const*, char const*) */

undefined4 isDirByOrgName(char *param_1,char *param_2)

{
  char *param1;
  int iVar1;
  undefined1 auStack_98 [20];
  uint local_84;
  
  param1 = (char *)(*(code *)PTR_nm_str_bin_0054b698)();
  iVar1 = (*(code *)PTR___lxstat_0054cd4c)(3,param1,auStack_98);
  if (iVar1 < 0) {
    (*(code *)PTR_printf_0054b63c)(PTR_UINT_005486a0 + -0x30d8,param1);
    (*(code *)PTR_operator_delete_0054f0c8)(param1);
    return 0;
  }
  if ((local_84 & 0xf000) == 0x4000) {
    (*(code *)PTR_operator_delete_0054f0c8)(param1);
    return 1;
  }
  (*(code *)PTR_operator_delete_0054f0c8)(param1);
  return 0;
}

--- from 0012a2f4 in isFileByOrgName:

/* ==== isFileByOrgName @ 0012a2d0 ==== */

/* isFileByOrgName(char const*, char const*) */

undefined4 isFileByOrgName(char *param_1,char *param_2)

{
  char *param1;
  int iVar1;
  undefined1 auStack_98 [20];
  uint local_84;
  
  param1 = (char *)(*(code *)PTR_nm_str_bin_0054b698)();
  iVar1 = (*(code *)PTR___lxstat_0054cd4c)(3,param1,auStack_98);
  if (iVar1 < 0) {
    (*(code *)PTR_printf_0054b63c)(PTR_UINT_005486a0 + -0x30d8,param1);
    (*(code *)PTR_operator_delete_0054f0c8)(param1);
    return 0;
  }
  if ((local_84 & 0xf000) == 0x8000) {
    (*(code *)PTR_operator_delete_0054f0c8)(param1);
    return 1;
  }
  (*(code *)PTR_operator_delete_0054f0c8)(param1);
  return 0;
}


############ SYMBOL qt_jpeg_quality ############

=== ref(s) to qt_jpeg_quality @ 00548470 ===
--- from 002855f4 in write_jpeg_image:

/* ==== write_jpeg_image @ 00285430 ==== */

/* write_jpeg_image(QImageIO*) */

void write_jpeg_image(QImageIO *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  bool bVar3;
  uint *puVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  undefined1 *puVar11;
  uint uVar12;
  uint uVar13;
  byte *pbVar14;
  undefined1 *puVar15;
  int iVar16;
  char local_328 [4];
  int *local_324;
  int local_320;
  undefined1 *local_31c;
  undefined4 local_318 [6];
  int *local_300;
  uint local_2fc;
  uint local_2f8;
  int local_2f4;
  undefined4 local_2f0;
  uint local_238;
  undefined *local_1a0 [34];
  undefined1 auStack_118 [240];
  int *local_28;
  
  (*(code *)PTR_QImage_0055134c)(&local_320,param_1);
  local_31c = (undefined1 *)0x0;
  local_28 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x1018);
  local_28[2] = (int)(PTR_LAB_00548708 + 0x51b4);
  local_28[3] = (int)(PTR_LAB_00548708 + 0x537c);
  local_28[4] = (int)(PTR_LAB_00548708 + 0x51ec);
  local_28[1] = 0x1000;
  puVar5 = PTR_jpeg_std_error_0054dddc;
  *local_28 = (int)(local_28 + 6);
  local_28[5] = (int)param_1;
  local_318[0] = (*(code *)puVar5)(local_1a0);
  local_1a0[0] = PTR_LAB_00548708 + 0x5314;
  iVar7 = (*(code *)PTR__setjmp_005499ec)(auStack_118);
  if (iVar7 != 0) goto LAB_00285514;
  (*(code *)PTR_jpeg_CreateCompress_0054b820)(local_318,0x3e,0x178);
  local_2fc = *(uint *)(local_320 + 4);
  local_300 = local_28;
  local_2f8 = *(uint *)(local_320 + 8);
  iVar7 = *(int *)(local_320 + 0xc);
  if (iVar7 == 8) {
LAB_00285834:
    iVar7 = *(int *)(local_320 + 0x10);
    iVar16 = *(int *)(local_320 + 0x1c);
    puVar4 = (uint *)(iVar16 + iVar7 * 4);
    do {
      bVar3 = true;
      puVar10 = puVar4 + -1;
      iVar7 = iVar7 + -1;
      if (iVar7 == -1) {
        local_2f4 = 1;
        local_2f0 = 1;
        goto LAB_002855d4;
      }
      pbVar14 = (byte *)((int)puVar4 + -2);
    } while (((uint)*pbVar14 == (uint)*(byte *)((int)puVar4 + -3)) &&
            (puVar4 = puVar10, (uint)*pbVar14 == (*puVar10 & 0xff)));
    bVar3 = false;
    local_2f4 = 3;
    local_2f0 = 2;
  }
  else {
    if (iVar7 == 0x20) {
      local_2f4 = 3;
      local_2f0 = 2;
    }
    else if (iVar7 == 1) goto LAB_00285834;
    iVar16 = 0;
    bVar3 = false;
  }
LAB_002855d4:
  (*(code *)PTR_jpeg_set_defaults_005500e8)(local_318);
  iVar7 = *(int *)PTR_qt_jpeg_quality_00549280;
  if (*(int *)(param_1 + 0x18) != 0) {
    local_328[0] = '\0';
    (*(code *)PTR_fromLatin1_0054e274)(&local_324,*(int *)(param_1 + 0x18),0xffffffff);
    iVar8 = (*(code *)PTR_toInt_0054981c)(&local_324,local_328,10);
    iVar9 = *local_324;
    *local_324 = iVar9 + -1;
    if (iVar9 + -1 == 0) {
      if (local_324 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    if ((local_328[0] != '\0') && (-1 < iVar8)) {
      if (iVar8 < 0x65) {
        iVar7 = iVar8;
      }
      else {
        (*(code *)PTR_qWarning_0054a494)
                  (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x6fb0,iVar8);
        iVar7 = 100;
      }
    }
  }
  (*(code *)PTR_jpeg_set_quality_005498b8)(local_318,iVar7,1);
  (*(code *)PTR_jpeg_start_compress_0054bdf4)(local_318,1);
  local_31c = (undefined1 *)(*(code *)PTR_operator_new___00551d64)(local_2fc * local_2f4);
  uVar6 = local_2fc;
  puVar5 = PTR_UINT_005486a0;
  if (local_238 < local_2f8) {
    do {
      while (uVar12 = local_238, puVar15 = local_31c, iVar7 = *(int *)(local_320 + 0xc), iVar7 != 8)
      {
        if (iVar7 == 0x20) {
          if (*(int *)(local_320 + 8) <= (int)local_238) {
            (*(code *)PTR_warningIndexRange_005517cc)(puVar5 + -0xce8,local_238);
          }
          puVar11 = (undefined1 *)0x0;
          if (*(int *)(local_320 + 0x20) != 0) {
            puVar11 = *(undefined1 **)(uVar12 * 4 + *(int *)(local_320 + 0x20));
          }
          uVar12 = 0;
          if (0 < (int)uVar6) {
            do {
              uVar12 = uVar12 + 1;
              *puVar15 = puVar11[2];
              puVar15[1] = puVar11[1];
              uVar2 = *puVar11;
              puVar11 = puVar11 + 4;
              puVar15[2] = uVar2;
              puVar15 = puVar15 + 3;
            } while (uVar6 != uVar12);
          }
        }
        else if (iVar7 == 1) {
          if (bVar3) {
            if (*(int *)(local_320 + 8) <= (int)local_238) {
              (*(code *)PTR_warningIndexRange_005517cc)(puVar5 + -0xce8,local_238);
            }
            iVar7 = 0;
            if (*(int *)(local_320 + 0x20) != 0) {
              iVar7 = *(int *)(uVar12 * 4 + *(int *)(local_320 + 0x20));
            }
            if (*(int *)(local_320 + 0x18) == 2) {
              uVar12 = 0;
              if (0 < (int)uVar6) {
                do {
                  iVar8 = (int)uVar12 >> 3;
                  uVar13 = uVar12 & 7;
                  puVar11 = puVar15 + uVar12;
                  uVar12 = uVar12 + 1;
                  *puVar11 = *(undefined1 *)
                              (((int)(uint)*(byte *)(iVar7 + iVar8) >> uVar13 & 1U) * 4 + iVar16 + 2
                              );
                } while (uVar6 != uVar12);
              }
            }
            else {
              uVar12 = 0;
              if (0 < (int)uVar6) {
                do {
                  iVar8 = (int)uVar12 >> 3;
                  uVar13 = ~uVar12;
                  puVar11 = puVar15 + uVar12;
                  uVar12 = uVar12 + 1;
                  *puVar11 = *(undefined1 *)
                              (((int)(uint)*(byte *)(iVar7 + iVar8) >> (uVar13 & 7) & 1U) * 4 +
                               iVar16 + 2);
                } while (uVar6 != uVar12);
              }
            }
          }
          else {
            if (*(int *)(local_320 + 8) <= (int)local_238) {
              (*(code *)PTR_warningIndexRange_005517cc)(puVar5 + -0xce8,local_238);
            }
            iVar7 = 0;
            if (*(int *)(local_320 + 0x20) != 0) {
              iVar7 = *(int *)(uVar12 * 4 + *(int *)(local_320 + 0x20));
            }
            if (*(int *)(local_320 + 0x18) == 2) {
              uVar12 = 0;
              if (0 < (int)uVar6) {
                do {
                  puVar11 = (undefined1 *)
                            (iVar16 + ((int)(uint)*(byte *)(iVar7 + ((int)uVar12 >> 3)) >>
                                       (uVar12 & 7) & 1U) * 4);
                  uVar12 = uVar12 + 1;
                  *puVar15 = puVar11[2];
                  puVar15[1] = puVar11[1];
                  puVar15[2] = *puVar11;
                  puVar15 = puVar15 + 3;
                } while (uVar6 != uVar12);
              }
            }
            else {
              uVar12 = 0;
              if (0 < (int)uVar6) {
                do {
                  puVar11 = (undefined1 *)
                            (iVar16 + ((int)(uint)*(byte *)(iVar7 + ((int)uVar12 >> 3)) >>
                                       (~uVar12 & 7) & 1U) * 4);
                  uVar12 = uVar12 + 1;
                  *puVar15 = puVar11[2];
                  puVar15[1] = puVar11[1];
                  puVar15[2] = *puVar11;
                  puVar15 = puVar15 + 3;
                } while (uVar6 != uVar12);
              }
            }
          }
        }
LAB_00285710:
        (*(code *)PTR_jpeg_write_scanlines_00549548)(local_318,&local_31c,1);
        if (local_2f8 <= local_238) goto LAB_002857e8;
      }
      if (!bVar3) {
        if (*(int *)(local_320 + 8) <= (int)local_238) {
          (*(code *)PTR_warningIndexRange_005517cc)(puVar5 + -0xce8,local_238);
        }
        pbVar14 = (byte *)0x0;
        if (*(int *)(local_320 + 0x20) != 0) {
          pbVar14 = *(byte **)(uVar12 * 4 + *(int *)(local_320 + 0x20));
        }
        uVar12 = 0;
        if (0 < (int)uVar6) {
          do {
            uVar12 = uVar12 + 1;
            *puVar15 = *(undefined1 *)((uint)*pbVar14 * 4 + iVar16 + 2);
            puVar15[1] = *(undefined1 *)((uint)*pbVar14 * 4 + iVar16 + 1);
            bVar1 = *pbVar14;
            pbVar14 = pbVar14 + 1;
            puVar15[2] = *(undefined1 *)((uint)bVar1 * 4 + iVar16);
            puVar15 = puVar15 + 3;
          } while (uVar6 != uVar12);
        }
        goto LAB_00285710;
      }
      if (*(int *)(local_320 + 8) <= (int)local_238) {
        (*(code *)PTR_warningIndexRange_005517cc)(puVar5 + -0xce8,local_238);
      }
      pbVar14 = (byte *)0x0;
      if (*(int *)(local_320 + 0x20) != 0) {
        pbVar14 = *(byte **)(uVar12 * 4 + *(int *)(local_320 + 0x20));
      }
      uVar12 = 0;
      if ((int)uVar6 < 1) goto LAB_00285710;
      do {
        bVar1 = *pbVar14;
        uVar12 = uVar12 + 1;
        pbVar14 = pbVar14 + 1;
        *puVar15 = *(undefined1 *)((uint)bVar1 * 4 + iVar16 + 2);
        puVar15 = puVar15 + 1;
      } while (uVar6 != uVar12);
      (*(code *)PTR_jpeg_write_scanlines_00549548)(local_318,&local_31c,1);
    } while (local_238 < local_2f8);
  }
LAB_002857e8:
  (*(code *)PTR_jpeg_finish_compress_0054a77c)(local_318);
  (*(code *)PTR_jpeg_destroy_compress_0054bd78)(local_318);
  (*(code *)PTR_setStatus_0054b2f8)(param_1,0);
LAB_00285514:
  (*(code *)PTR_operator_delete_0054f0c8)(local_28);
  (*(code *)PTR_operator_delete_0054f0c8)(local_31c);
  (*(code *)PTR__QImage_0054c62c)(&local_320);
  return;
}

