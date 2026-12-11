
############ SYMBOL bChooseIME ############

=== ref(s) to bChooseIME @ 00554a91 ===
--- from 0033befc in QLineEdit::focusInEvent:

/* ==== QLineEdit::focusInEvent @ 0033ba64 ==== */

/* QLineEdit::focusInEvent(QFocusEvent*) */

void QLineEdit::focusInEvent(QFocusEvent *param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *local_b0 [2];
  undefined *local_a8 [2];
  undefined *local_a0 [2];
  undefined *local_98 [2];
  undefined *local_90 [2];
  undefined *local_88 [2];
  undefined *local_80 [2];
  undefined *local_78 [2];
  undefined *local_70 [2];
  undefined *local_68 [2];
  undefined *local_60 [2];
  undefined1 auStack_58 [24];
  undefined1 auStack_40 [24];
  
  puVar7 = PTR_blinkOn_0054dc10;
  *(undefined1 *)(*(int *)(param_1 + 0xa0) + 0x14) = 1;
  param_1[0xb8] = (QFocusEvent)0x0;
  (*(code *)puVar7)();
  iVar2 = (*(code *)PTR_reason_0054e6f0)();
  if (iVar2 == 1) {
    (*(code *)PTR_selectAll_0054fc70)(param_1);
  }
  puVar7 = PTR_repaint_00549944;
  iVar5 = *(int *)(param_1 + 0x50);
  iVar2 = *(int *)(param_1 + 0x58);
  iVar6 = *(int *)(param_1 + 0x54);
  iVar4 = *(int *)(param_1 + 0x4c);
  *(undefined1 *)(*(int *)(param_1 + 0xa0) + 0x14) = 1;
  (*(code *)puVar7)(param_1,0,0,(iVar6 - iVar4) + 1,(iVar2 - iVar5) + 1,0);
  iVar2 = (*(code *)PTR_isReadOnly_0054be8c)(param_1);
  if ((iVar2 == 0) && (param_1[0xc6] != (QFocusEvent)0x0)) {
    iVar2 = (*(code *)PTR_reason_0054e6f0)();
    puVar7 = PTR_PTR_0054867c;
    if ((iVar2 != 2) || (PTR_PTR_0054867c[0x4a91] == '\0')) {
      iVar2 = *(int *)(PTR_PTR_0054867c + 0x4aa4);
      if (iVar2 == 0) {
        (*(code *)PTR_QCString_0054ab24)
                  (local_80,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4198);
        uVar3 = (*(code *)PTR_operator_new_00549ef4)(0x28);
        puVar8 = PTR_vtable_0054946c;
        (*(code *)PTR_QCopChannel_00548bd4)(uVar3,local_80,0,0);
        puVar1 = PTR__QGArray_0054a964;
        local_80[0] = puVar8 + 8;
        *(undefined4 *)(puVar7 + 0x4aa4) = uVar3;
        (*(code *)puVar1)(local_80);
        iVar2 = *(int *)(puVar7 + 0x4aa4);
      }
      else {
        puVar8 = PTR_vtable_0054946c;
      }
      puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
      (*(code *)PTR_disconnect_005502b4)
                (iVar2,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4188,param_1,
                 PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4158);
      (*(code *)PTR_connect_00550130)
                (*(undefined4 *)(puVar7 + 0x4aa4),puVar1 + -0x4188,param_1,puVar1 + -0x4158);
      (*(code *)PTR_QGArray_0054a59c)(local_68);
      puVar8 = puVar8 + 8;
      local_68[0] = puVar8;
      (*(code *)PTR_QGArray_0054f5a8)(local_88,local_68);
      local_88[0] = puVar8;
      (*(code *)PTR_QDataStream_0054f22c)(auStack_58,local_88,2);
      local_88[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_88);
      puVar7 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
      (*(code *)PTR_operator<<_0054e058)(auStack_58,(int)*(short *)(param_1 + 0xc2));
      (*(code *)PTR_QCString_0054ab24)(local_90,puVar7 + -0x41d0);
      (*(code *)PTR_QCString_0054ab24)
                (local_98,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4128);
      (*(code *)PTR_send_0054c12c)(local_90,local_98,local_68);
      local_98[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_98);
      local_90[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_90);
      (*(code *)PTR_QGArray_0054a59c)(local_60);
      local_60[0] = puVar8;
      (*(code *)PTR_QGArray_0054f5a8)(local_a0,local_60);
      local_a0[0] = puVar8;
      (*(code *)PTR_QDataStream_0054f22c)(auStack_40,local_a0,2);
      local_a0[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_a0);
      (*(code *)PTR_operator<<_0054e058)(auStack_40,(int)*(short *)(param_1 + 0xc4));
      (*(code *)PTR_QCString_0054ab24)(local_a8,puVar7 + -0x41d0);
      (*(code *)PTR_QCString_0054ab24)
                (local_b0,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4108);
      (*(code *)PTR_send_0054c12c)(local_a8,local_b0,local_60);
      local_b0[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_b0);
      local_a8[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_a8);
      (*(code *)PTR__QDataStream_0054e60c)(auStack_40);
      local_60[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_60);
      (*(code *)PTR__QDataStream_0054e60c)(auStack_58);
      local_68[0] = puVar8;
      (*(code *)PTR__QGArray_0054a964)(local_68);
    }
  }
  else {
    (*(code *)PTR_QCString_0054ab24)
              (local_70,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_78,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41ac);
    (*(code *)PTR_send_0054e530)(local_70,local_78);
    puVar7 = PTR_vtable_0054946c + 8;
    local_78[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_78);
    local_70[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_70);
  }
  return;
}

--- from 0033b780 in QLineEdit::qcopReceive:

/* ==== QLineEdit::qcopReceive @ 0033b6d0 ==== */

/* QLineEdit::qcopReceive(QCString const&, QArray<char> const&) */

void __thiscall QLineEdit::qcopReceive(QLineEdit *this,QCString *param_1,QArray *param_2)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *local_38 [2];
  undefined1 auStack_30 [24];
  
  iVar1 = (*(code *)PTR_hasFocus_00550dd0)();
  if (iVar1 != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 4) + 4);
    if (iVar1 == 0) {
      if (PTR_s_________ddhhhhd_b________004efff8_8_00548690 == (undefined *)0x4200)
      goto LAB_0033b7b8;
    }
    else {
      iVar2 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4200,iVar1);
      if (iVar2 == 0) {
LAB_0033b7b8:
        (*(code *)PTR_QGArray_0054f5a8)(local_38,param_2);
        puVar3 = PTR_vtable_0054946c + 8;
        local_38[0] = puVar3;
        (*(code *)PTR_QDataStream_0054f22c)(auStack_30,local_38,1);
        local_38[0] = puVar3;
        (*(code *)PTR__QGArray_0054a964)(local_38);
        (*(code *)PTR_operator>>_0054ca5c)(auStack_30,this + 0xc4);
        puVar3 = PTR__QDataStream_0054e60c;
        PTR_PTR_0054867c[0x4a91] = 0;
        (*(code *)puVar3)(auStack_30);
        return;
      }
    }
    if (iVar1 == 0) {
      iVar1 = -(int)(PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc);
    }
    else {
      iVar1 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc,iVar1);
    }
    if (iVar1 == 0) {
      PTR_PTR_0054867c[0x4a91] = 1;
    }
  }
  return;
}

--- from 0033b83c in QLineEdit::qcopReceive:

/* ==== QLineEdit::qcopReceive @ 0033b6d0 ==== */

/* QLineEdit::qcopReceive(QCString const&, QArray<char> const&) */

void __thiscall QLineEdit::qcopReceive(QLineEdit *this,QCString *param_1,QArray *param_2)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *local_38 [2];
  undefined1 auStack_30 [24];
  
  iVar1 = (*(code *)PTR_hasFocus_00550dd0)();
  if (iVar1 != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 4) + 4);
    if (iVar1 == 0) {
      if (PTR_s_________ddhhhhd_b________004efff8_8_00548690 == (undefined *)0x4200)
      goto LAB_0033b7b8;
    }
    else {
      iVar2 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4200,iVar1);
      if (iVar2 == 0) {
LAB_0033b7b8:
        (*(code *)PTR_QGArray_0054f5a8)(local_38,param_2);
        puVar3 = PTR_vtable_0054946c + 8;
        local_38[0] = puVar3;
        (*(code *)PTR_QDataStream_0054f22c)(auStack_30,local_38,1);
        local_38[0] = puVar3;
        (*(code *)PTR__QGArray_0054a964)(local_38);
        (*(code *)PTR_operator>>_0054ca5c)(auStack_30,this + 0xc4);
        puVar3 = PTR__QDataStream_0054e60c;
        PTR_PTR_0054867c[0x4a91] = 0;
        (*(code *)puVar3)(auStack_30);
        return;
      }
    }
    if (iVar1 == 0) {
      iVar1 = -(int)(PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc);
    }
    else {
      iVar1 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc,iVar1);
    }
    if (iVar1 == 0) {
      PTR_PTR_0054867c[0x4a91] = 1;
    }
  }
  return;
}


=== ref(s) to bChooseIME @ 00554b00 ===
--- from 003868e8 in QMultiLineEdit::qcopReceive:

/* ==== QMultiLineEdit::qcopReceive @ 00386838 ==== */

/* QMultiLineEdit::qcopReceive(QCString const&, QArray<char> const&) */

void __thiscall QMultiLineEdit::qcopReceive(QMultiLineEdit *this,QCString *param_1,QArray *param_2)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *local_38 [2];
  undefined1 auStack_30 [24];
  
  iVar1 = (*(code *)PTR_hasFocus_00550dd0)();
  if (iVar1 != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 4) + 4);
    if (iVar1 == 0) {
      if (PTR_s_________ddhhhhd_b________004efff8_8_00548690 == (undefined *)0x4200)
      goto LAB_00386920;
    }
    else {
      iVar2 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4200,iVar1);
      if (iVar2 == 0) {
LAB_00386920:
        (*(code *)PTR_QGArray_0054f5a8)(local_38,param_2);
        puVar3 = PTR_vtable_0054946c + 8;
        local_38[0] = puVar3;
        (*(code *)PTR_QDataStream_0054f22c)(auStack_30,local_38,1);
        local_38[0] = puVar3;
        (*(code *)PTR__QGArray_0054a964)(local_38);
        (*(code *)PTR_operator>>_0054ca5c)(auStack_30,this + 0x13a);
        puVar3 = PTR__QDataStream_0054e60c;
        PTR_PTR_0054867c[0x4b00] = 0;
        (*(code *)puVar3)(auStack_30);
        return;
      }
    }
    if (iVar1 == 0) {
      iVar1 = -(int)(PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc);
    }
    else {
      iVar1 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc,iVar1);
    }
    if (iVar1 == 0) {
      PTR_PTR_0054867c[0x4b00] = 1;
    }
  }
  return;
}

--- from 003869a4 in QMultiLineEdit::qcopReceive:

/* ==== QMultiLineEdit::qcopReceive @ 00386838 ==== */

/* QMultiLineEdit::qcopReceive(QCString const&, QArray<char> const&) */

void __thiscall QMultiLineEdit::qcopReceive(QMultiLineEdit *this,QCString *param_1,QArray *param_2)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *local_38 [2];
  undefined1 auStack_30 [24];
  
  iVar1 = (*(code *)PTR_hasFocus_00550dd0)();
  if (iVar1 != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 4) + 4);
    if (iVar1 == 0) {
      if (PTR_s_________ddhhhhd_b________004efff8_8_00548690 == (undefined *)0x4200)
      goto LAB_00386920;
    }
    else {
      iVar2 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4200,iVar1);
      if (iVar2 == 0) {
LAB_00386920:
        (*(code *)PTR_QGArray_0054f5a8)(local_38,param_2);
        puVar3 = PTR_vtable_0054946c + 8;
        local_38[0] = puVar3;
        (*(code *)PTR_QDataStream_0054f22c)(auStack_30,local_38,1);
        local_38[0] = puVar3;
        (*(code *)PTR__QGArray_0054a964)(local_38);
        (*(code *)PTR_operator>>_0054ca5c)(auStack_30,this + 0x13a);
        puVar3 = PTR__QDataStream_0054e60c;
        PTR_PTR_0054867c[0x4b00] = 0;
        (*(code *)puVar3)(auStack_30);
        return;
      }
    }
    if (iVar1 == 0) {
      iVar1 = -(int)(PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc);
    }
    else {
      iVar1 = (*(code *)PTR_strcmp_005507c0)
                        (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41dc,iVar1);
    }
    if (iVar1 == 0) {
      PTR_PTR_0054867c[0x4b00] = 1;
    }
  }
  return;
}


############ SYMBOL g_buffer ############

=== ref(s) to g_buffer @ 005533ac ===
--- from 0017d8b4 in QVNCServer::sendHextile:

/* ==== QVNCServer::sendHextile @ 0017d568 ==== */

/* QVNCServer::sendHextile() */

void __thiscall QVNCServer::sendHextile(QVNCServer *this)

{
  ushort uVar1;
  undefined *puVar2;
  undefined *puVar3;
  ushort uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined1 *puVar10;
  uint uVar11;
  int iVar12;
  ushort *puVar13;
  uint *puVar14;
  int iVar15;
  ushort *puVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  undefined1 local_58 [2];
  ushort local_56;
  undefined1 local_54;
  undefined1 uStack_53;
  undefined1 local_52;
  undefined1 local_51;
  undefined1 local_50;
  undefined1 local_4f;
  undefined1 local_4e;
  ushort local_4c;
  undefined2 uStack_4a;
  ushort local_48;
  undefined2 uStack_46;
  undefined4 local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  int local_2c;
  
  (*(code *)PTR_lock_0054f130)(*(undefined4 *)PTR_lock_0054cef4,1);
  local_56 = 0;
  iVar5 = *(int *)(PTR_PTR_0054867c + 0x339c);
  iVar7 = *(int *)(iVar5 + 0x434) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x434) + 0x1e;
  }
  local_38 = iVar7 >> 4;
  iVar7 = *(int *)(iVar5 + 0x430) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x430) + 0x1e;
  }
  uVar19 = iVar7 >> 4;
  if ((**(char **)(iVar5 + 0x494) != '\0') && (uVar11 = 0, 0 < (int)local_38)) {
    do {
      if (0 < (int)uVar19) {
        pcVar6 = *(char **)(iVar5 + 0x494) + uVar11 * 0x50;
        uVar8 = 0;
        do {
          pcVar6 = pcVar6 + 1;
          uVar8 = uVar8 + 1;
          if (*pcVar6 != '\0') {
            local_56 = local_56 + 1;
          }
        } while (uVar19 != uVar8);
      }
      uVar11 = uVar11 + 1;
    } while (local_38 != uVar11);
  }
  local_4e = (undefined1)local_56;
  uVar4 = local_56 << 8;
  uVar1 = local_56 >> 8;
  local_56._0_1_ = (undefined1)(local_56 >> 8);
  local_4f = (undefined1)local_56;
  local_51 = 0;
  local_50 = 0;
  local_56 = uVar1 | uVar4;
  (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_51,4);
  if (**(char **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) != '\0') {
    if (0 < (int)local_38) {
      local_3c = 0;
      local_40 = 0x10;
      iVar5 = 0;
      do {
        uVar11 = local_3c & 0xfff;
        uVar8 = uVar11 * 0x10;
        if (*(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) < (int)(uVar8 + 0x10)) {
          local_40 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) + uVar11 * -0x10 & 0xffff
          ;
        }
        if (0 < (int)uVar19) {
          local_34 = (local_3c & 0xfff) >> 4 | (uVar8 & 0xff) << 8;
          local_30 = local_40 >> 8 | (local_40 & 0xff) << 8;
          local_2c = uVar11 * 0x1400;
          uVar11 = 0;
          uVar20 = 0x10;
          iVar7 = uVar8 + local_40;
          do {
            uVar18 = (uVar11 & 0xfff) * 0x10;
            if (*(char *)(iVar5 + *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) + uVar11 + 1
                         ) != '\0') {
              iVar9 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x430);
              if (iVar9 < (int)(uVar18 + 0x10)) {
                uVar20 = iVar9 + (uVar11 & 0xfff) * -0x10 & 0xffff;
              }
              _local_48 = CONCAT22((short)local_30,
                                   (ushort)(uVar20 >> 8) | (ushort)((uVar20 & 0xff) << 8));
              _local_4c = CONCAT22((short)local_34,
                                   (ushort)((uVar11 & 0xfff) >> 4) | (ushort)((uVar18 & 0xff) << 8))
              ;
              local_44 = 0x5000000;
              (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_4c,0xc);
              puVar2 = PTR_PTR_0054867c;
              iVar9 = 0;
              if ((int)uVar8 < iVar7) {
                iVar17 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x40c);
                iVar12 = (uVar18 + local_2c) * 4;
                puVar16 = (ushort *)(PTR_PTR_0054867c + 0x33ac);
                do {
                  puVar14 = (uint *)(iVar12 + iVar17);
                  iVar15 = 0;
                  puVar13 = puVar16;
                  do {
                    uVar18 = *puVar14;
                    iVar15 = iVar15 + 1;
                    *puVar13 = (ushort)((uVar18 & 0xf8) >> 3) | (ushort)((uVar18 & 0xfc00) >> 5) |
                               (ushort)(uVar18 >> 8) & 0xf800;
                    puVar14 = puVar14 + 1;
                    puVar13 = puVar13 + 1;
                  } while (iVar15 != 0x10);
                  iVar9 = iVar9 + 1;
                  puVar16 = puVar16 + 0x10;
                  iVar12 = iVar12 + 0x500;
                } while ((int)(iVar9 + uVar8) < iVar7);
              }
              puVar3 = PTR_PTR_0054867c;
              iVar9 = uVar20 * local_40;
              iVar12 = (*(code *)PTR_checkFill_00550be4)(this,puVar2 + 0x33ac,iVar9);
              if (iVar12 == 0) {
                local_58[0] = 1;
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),local_58,1);
                (**(code **)(**(int **)(this + 0x2c) + 100))
                          (*(int **)(this + 0x2c),puVar3 + 0x33ac,iVar9 * 2);
              }
              else {
                local_52 = puVar3[0x33ad];
                _local_54 = CONCAT11(puVar3[0x33ac],2);
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_54,3);
              }
            }
            uVar11 = uVar11 + 1;
          } while (uVar19 != uVar11);
        }
        (**(code **)(**(int **)(this + 0x2c) + 0x4c))();
        iVar7 = (*(code *)PTR_state_00549970)(*(undefined4 *)(this + 0x2c));
        if (iVar7 == 0) break;
        local_3c = local_3c + 1;
        iVar5 = iVar5 + 0x50;
      } while (local_38 != local_3c);
    }
    puVar2 = PTR_memset_0054a00c;
    puVar10 = *(undefined1 **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494);
    *puVar10 = 0;
    (*(code *)puVar2)(puVar10 + 1,0,local_38 * 0x50);
  }
  (*(code *)PTR_unlock_0054e3c8)(*(undefined4 *)PTR_lock_0054cef4);
  return;
}

--- from 0017d8e8 in QVNCServer::sendHextile:

/* ==== QVNCServer::sendHextile @ 0017d568 ==== */

/* QVNCServer::sendHextile() */

void __thiscall QVNCServer::sendHextile(QVNCServer *this)

{
  ushort uVar1;
  undefined *puVar2;
  undefined *puVar3;
  ushort uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined1 *puVar10;
  uint uVar11;
  int iVar12;
  ushort *puVar13;
  uint *puVar14;
  int iVar15;
  ushort *puVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  undefined1 local_58 [2];
  ushort local_56;
  undefined1 local_54;
  undefined1 uStack_53;
  undefined1 local_52;
  undefined1 local_51;
  undefined1 local_50;
  undefined1 local_4f;
  undefined1 local_4e;
  ushort local_4c;
  undefined2 uStack_4a;
  ushort local_48;
  undefined2 uStack_46;
  undefined4 local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  int local_2c;
  
  (*(code *)PTR_lock_0054f130)(*(undefined4 *)PTR_lock_0054cef4,1);
  local_56 = 0;
  iVar5 = *(int *)(PTR_PTR_0054867c + 0x339c);
  iVar7 = *(int *)(iVar5 + 0x434) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x434) + 0x1e;
  }
  local_38 = iVar7 >> 4;
  iVar7 = *(int *)(iVar5 + 0x430) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x430) + 0x1e;
  }
  uVar19 = iVar7 >> 4;
  if ((**(char **)(iVar5 + 0x494) != '\0') && (uVar11 = 0, 0 < (int)local_38)) {
    do {
      if (0 < (int)uVar19) {
        pcVar6 = *(char **)(iVar5 + 0x494) + uVar11 * 0x50;
        uVar8 = 0;
        do {
          pcVar6 = pcVar6 + 1;
          uVar8 = uVar8 + 1;
          if (*pcVar6 != '\0') {
            local_56 = local_56 + 1;
          }
        } while (uVar19 != uVar8);
      }
      uVar11 = uVar11 + 1;
    } while (local_38 != uVar11);
  }
  local_4e = (undefined1)local_56;
  uVar4 = local_56 << 8;
  uVar1 = local_56 >> 8;
  local_56._0_1_ = (undefined1)(local_56 >> 8);
  local_4f = (undefined1)local_56;
  local_51 = 0;
  local_50 = 0;
  local_56 = uVar1 | uVar4;
  (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_51,4);
  if (**(char **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) != '\0') {
    if (0 < (int)local_38) {
      local_3c = 0;
      local_40 = 0x10;
      iVar5 = 0;
      do {
        uVar11 = local_3c & 0xfff;
        uVar8 = uVar11 * 0x10;
        if (*(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) < (int)(uVar8 + 0x10)) {
          local_40 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) + uVar11 * -0x10 & 0xffff
          ;
        }
        if (0 < (int)uVar19) {
          local_34 = (local_3c & 0xfff) >> 4 | (uVar8 & 0xff) << 8;
          local_30 = local_40 >> 8 | (local_40 & 0xff) << 8;
          local_2c = uVar11 * 0x1400;
          uVar11 = 0;
          uVar20 = 0x10;
          iVar7 = uVar8 + local_40;
          do {
            uVar18 = (uVar11 & 0xfff) * 0x10;
            if (*(char *)(iVar5 + *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) + uVar11 + 1
                         ) != '\0') {
              iVar9 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x430);
              if (iVar9 < (int)(uVar18 + 0x10)) {
                uVar20 = iVar9 + (uVar11 & 0xfff) * -0x10 & 0xffff;
              }
              _local_48 = CONCAT22((short)local_30,
                                   (ushort)(uVar20 >> 8) | (ushort)((uVar20 & 0xff) << 8));
              _local_4c = CONCAT22((short)local_34,
                                   (ushort)((uVar11 & 0xfff) >> 4) | (ushort)((uVar18 & 0xff) << 8))
              ;
              local_44 = 0x5000000;
              (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_4c,0xc);
              puVar2 = PTR_PTR_0054867c;
              iVar9 = 0;
              if ((int)uVar8 < iVar7) {
                iVar17 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x40c);
                iVar12 = (uVar18 + local_2c) * 4;
                puVar16 = (ushort *)(PTR_PTR_0054867c + 0x33ac);
                do {
                  puVar14 = (uint *)(iVar12 + iVar17);
                  iVar15 = 0;
                  puVar13 = puVar16;
                  do {
                    uVar18 = *puVar14;
                    iVar15 = iVar15 + 1;
                    *puVar13 = (ushort)((uVar18 & 0xf8) >> 3) | (ushort)((uVar18 & 0xfc00) >> 5) |
                               (ushort)(uVar18 >> 8) & 0xf800;
                    puVar14 = puVar14 + 1;
                    puVar13 = puVar13 + 1;
                  } while (iVar15 != 0x10);
                  iVar9 = iVar9 + 1;
                  puVar16 = puVar16 + 0x10;
                  iVar12 = iVar12 + 0x500;
                } while ((int)(iVar9 + uVar8) < iVar7);
              }
              puVar3 = PTR_PTR_0054867c;
              iVar9 = uVar20 * local_40;
              iVar12 = (*(code *)PTR_checkFill_00550be4)(this,puVar2 + 0x33ac,iVar9);
              if (iVar12 == 0) {
                local_58[0] = 1;
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),local_58,1);
                (**(code **)(**(int **)(this + 0x2c) + 100))
                          (*(int **)(this + 0x2c),puVar3 + 0x33ac,iVar9 * 2);
              }
              else {
                local_52 = puVar3[0x33ad];
                _local_54 = CONCAT11(puVar3[0x33ac],2);
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_54,3);
              }
            }
            uVar11 = uVar11 + 1;
          } while (uVar19 != uVar11);
        }
        (**(code **)(**(int **)(this + 0x2c) + 0x4c))();
        iVar7 = (*(code *)PTR_state_00549970)(*(undefined4 *)(this + 0x2c));
        if (iVar7 == 0) break;
        local_3c = local_3c + 1;
        iVar5 = iVar5 + 0x50;
      } while (local_38 != local_3c);
    }
    puVar2 = PTR_memset_0054a00c;
    puVar10 = *(undefined1 **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494);
    *puVar10 = 0;
    (*(code *)puVar2)(puVar10 + 1,0,local_38 * 0x50);
  }
  (*(code *)PTR_unlock_0054e3c8)(*(undefined4 *)PTR_lock_0054cef4);
  return;
}

--- from 0017d910 in QVNCServer::sendHextile:

/* ==== QVNCServer::sendHextile @ 0017d568 ==== */

/* QVNCServer::sendHextile() */

void __thiscall QVNCServer::sendHextile(QVNCServer *this)

{
  ushort uVar1;
  undefined *puVar2;
  undefined *puVar3;
  ushort uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined1 *puVar10;
  uint uVar11;
  int iVar12;
  ushort *puVar13;
  uint *puVar14;
  int iVar15;
  ushort *puVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  undefined1 local_58 [2];
  ushort local_56;
  undefined1 local_54;
  undefined1 uStack_53;
  undefined1 local_52;
  undefined1 local_51;
  undefined1 local_50;
  undefined1 local_4f;
  undefined1 local_4e;
  ushort local_4c;
  undefined2 uStack_4a;
  ushort local_48;
  undefined2 uStack_46;
  undefined4 local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  int local_2c;
  
  (*(code *)PTR_lock_0054f130)(*(undefined4 *)PTR_lock_0054cef4,1);
  local_56 = 0;
  iVar5 = *(int *)(PTR_PTR_0054867c + 0x339c);
  iVar7 = *(int *)(iVar5 + 0x434) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x434) + 0x1e;
  }
  local_38 = iVar7 >> 4;
  iVar7 = *(int *)(iVar5 + 0x430) + 0xf;
  if (iVar7 < 0) {
    iVar7 = *(int *)(iVar5 + 0x430) + 0x1e;
  }
  uVar19 = iVar7 >> 4;
  if ((**(char **)(iVar5 + 0x494) != '\0') && (uVar11 = 0, 0 < (int)local_38)) {
    do {
      if (0 < (int)uVar19) {
        pcVar6 = *(char **)(iVar5 + 0x494) + uVar11 * 0x50;
        uVar8 = 0;
        do {
          pcVar6 = pcVar6 + 1;
          uVar8 = uVar8 + 1;
          if (*pcVar6 != '\0') {
            local_56 = local_56 + 1;
          }
        } while (uVar19 != uVar8);
      }
      uVar11 = uVar11 + 1;
    } while (local_38 != uVar11);
  }
  local_4e = (undefined1)local_56;
  uVar4 = local_56 << 8;
  uVar1 = local_56 >> 8;
  local_56._0_1_ = (undefined1)(local_56 >> 8);
  local_4f = (undefined1)local_56;
  local_51 = 0;
  local_50 = 0;
  local_56 = uVar1 | uVar4;
  (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_51,4);
  if (**(char **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) != '\0') {
    if (0 < (int)local_38) {
      local_3c = 0;
      local_40 = 0x10;
      iVar5 = 0;
      do {
        uVar11 = local_3c & 0xfff;
        uVar8 = uVar11 * 0x10;
        if (*(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) < (int)(uVar8 + 0x10)) {
          local_40 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x424) + uVar11 * -0x10 & 0xffff
          ;
        }
        if (0 < (int)uVar19) {
          local_34 = (local_3c & 0xfff) >> 4 | (uVar8 & 0xff) << 8;
          local_30 = local_40 >> 8 | (local_40 & 0xff) << 8;
          local_2c = uVar11 * 0x1400;
          uVar11 = 0;
          uVar20 = 0x10;
          iVar7 = uVar8 + local_40;
          do {
            uVar18 = (uVar11 & 0xfff) * 0x10;
            if (*(char *)(iVar5 + *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494) + uVar11 + 1
                         ) != '\0') {
              iVar9 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x430);
              if (iVar9 < (int)(uVar18 + 0x10)) {
                uVar20 = iVar9 + (uVar11 & 0xfff) * -0x10 & 0xffff;
              }
              _local_48 = CONCAT22((short)local_30,
                                   (ushort)(uVar20 >> 8) | (ushort)((uVar20 & 0xff) << 8));
              _local_4c = CONCAT22((short)local_34,
                                   (ushort)((uVar11 & 0xfff) >> 4) | (ushort)((uVar18 & 0xff) << 8))
              ;
              local_44 = 0x5000000;
              (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_4c,0xc);
              puVar2 = PTR_PTR_0054867c;
              iVar9 = 0;
              if ((int)uVar8 < iVar7) {
                iVar17 = *(int *)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x40c);
                iVar12 = (uVar18 + local_2c) * 4;
                puVar16 = (ushort *)(PTR_PTR_0054867c + 0x33ac);
                do {
                  puVar14 = (uint *)(iVar12 + iVar17);
                  iVar15 = 0;
                  puVar13 = puVar16;
                  do {
                    uVar18 = *puVar14;
                    iVar15 = iVar15 + 1;
                    *puVar13 = (ushort)((uVar18 & 0xf8) >> 3) | (ushort)((uVar18 & 0xfc00) >> 5) |
                               (ushort)(uVar18 >> 8) & 0xf800;
                    puVar14 = puVar14 + 1;
                    puVar13 = puVar13 + 1;
                  } while (iVar15 != 0x10);
                  iVar9 = iVar9 + 1;
                  puVar16 = puVar16 + 0x10;
                  iVar12 = iVar12 + 0x500;
                } while ((int)(iVar9 + uVar8) < iVar7);
              }
              puVar3 = PTR_PTR_0054867c;
              iVar9 = uVar20 * local_40;
              iVar12 = (*(code *)PTR_checkFill_00550be4)(this,puVar2 + 0x33ac,iVar9);
              if (iVar12 == 0) {
                local_58[0] = 1;
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),local_58,1);
                (**(code **)(**(int **)(this + 0x2c) + 100))
                          (*(int **)(this + 0x2c),puVar3 + 0x33ac,iVar9 * 2);
              }
              else {
                local_52 = puVar3[0x33ad];
                _local_54 = CONCAT11(puVar3[0x33ac],2);
                (**(code **)(**(int **)(this + 0x2c) + 100))(*(int **)(this + 0x2c),&local_54,3);
              }
            }
            uVar11 = uVar11 + 1;
          } while (uVar19 != uVar11);
        }
        (**(code **)(**(int **)(this + 0x2c) + 0x4c))();
        iVar7 = (*(code *)PTR_state_00549970)(*(undefined4 *)(this + 0x2c));
        if (iVar7 == 0) break;
        local_3c = local_3c + 1;
        iVar5 = iVar5 + 0x50;
      } while (local_38 != local_3c);
    }
    puVar2 = PTR_memset_0054a00c;
    puVar10 = *(undefined1 **)(*(int *)(PTR_PTR_0054867c + 0x339c) + 0x494);
    *puVar10 = 0;
    (*(code *)puVar2)(puVar10 + 1,0,local_38 * 0x50);
  }
  (*(code *)PTR_unlock_0054e3c8)(*(undefined4 *)PTR_lock_0054cef4);
  return;
}


############ SYMBOL mouse_down ############

=== ref(s) to mouse_down @ 00553e00 ===
--- from 0020ef14 in QWSServer::sendMouseEvent:

/* ==== QWSServer::sendMouseEvent @ 0020eed4 ==== */

/* QWSServer::sendMouseEvent(QPoint const&, int) */

void QWSServer::sendMouseEvent(QPoint *param_1,int param_2)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  code *pcVar7;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  piVar5 = (int *)PTR_qwsServer_00550120;
  puVar2 = PTR_ignoreEvents_0054a188;
  if (param_2 == 0) {
    cVar1 = *PTR_ignoreEvents_0054a188;
    PTR_PTR_0054867c[0x3e00] = 0;
    pcVar7 = (code *)PTR_showCursor_0054fb44;
    iVar4 = *piVar5;
    if (cVar1 != '\0') {
      *puVar2 = 0;
      goto LAB_0020ef7c;
    }
  }
  else {
    if (PTR_PTR_0054867c[0x3e00] == '\0') {
      iVar4 = *(int *)param_1;
      PTR_PTR_0054867c[0x3e00] = 1;
      iVar3 = *(int *)(param_1 + 4);
      if (((iVar4 + 0x1fU < 0x177) && (-1 < iVar3)) && (iVar3 < 0x115)) {
        if (iVar4 + 0x1fU < 0x1f) {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a74);
        }
        else if (iVar4 < 0x141) {
          if (iVar3 < 0xf1) goto LAB_0020ef24;
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0x3f;
          }
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar4 >> 6) * 4 + 0x1aac);
        }
        else {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a90);
        }
        if (iVar4 != 0xffff) {
          return;
        }
      }
    }
LAB_0020ef24:
    piVar5 = (int *)PTR_qwsServer_00550120;
    iVar4 = *(int *)PTR_qwsServer_00550120;
    if (*PTR_ignoreEvents_0054a188 != '\0') {
LAB_0020ef74:
      pcVar7 = (code *)PTR_showCursor_0054fb44;
LAB_0020ef7c:
      (*pcVar7)();
      (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
      return;
    }
    iVar3 = *(int *)(*(int *)(iVar4 + 0x54) + 8);
    if (*(char *)(*(int *)(iVar4 + 0x54) + 0x10) == '\0') {
      *PTR_ignoreEvents_0054a188 = 0;
    }
    else if (iVar3 != 0 && iVar3 != *(int *)(iVar4 + 0x58)) {
      *PTR_ignoreEvents_0054a188 = 1;
      goto LAB_0020ef74;
    }
  }
  (*(code *)PTR_showCursor_0054fb44)(iVar4);
  puVar2 = PTR_qt_screen_0054fc1c;
  (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
  local_30 = 0;
  local_2c = 0;
  iVar4 = (**(code **)(**(int **)puVar2 + 0x88))();
  if (iVar4 == 0) {
    local_30 = *(undefined4 *)param_1;
    local_2c = *(undefined4 *)(param_1 + 4);
  }
  else {
    piVar6 = *(int **)puVar2;
    local_24 = piVar6[0x10d];
    local_28 = piVar6[0x10c];
    (**(code **)(*piVar6 + 0x68))(&local_20,piVar6,param_1,&local_28);
    local_30 = local_20;
    local_2c = local_1c;
  }
  puVar2 = PTR_PTR_0054867c;
  if ((PTR_PTR_0054867c[0x3e01] == '\0') && (*(int *)(*piVar5 + 0x60) == 0)) {
    piVar5 = *(int **)(PTR_PTR_0054867c + 0x3dd4);
    if ((piVar5 != (int *)0x0) &&
       (iVar4 = (**(code **)(*piVar5 + 0x3c))(piVar5,&local_30,param_2), iVar4 != 0))
    goto LAB_0020f098;
  }
  if ((param_2 & 7U) != 0) {
    puVar2[0x3e01] = 1;
  }
  (*(code *)PTR_sendMouseEventUnfiltered_0054e880)(param_1,param_2);
LAB_0020f098:
  if (((param_2 & 7U) != 0) && (puVar2[0x3e01] != '\0')) {
    PTR_PTR_0054867c[0x3e01] = 0;
  }
  return;
}

--- from 0020f0ec in QWSServer::sendMouseEvent:

/* ==== QWSServer::sendMouseEvent @ 0020eed4 ==== */

/* QWSServer::sendMouseEvent(QPoint const&, int) */

void QWSServer::sendMouseEvent(QPoint *param_1,int param_2)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  code *pcVar7;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  piVar5 = (int *)PTR_qwsServer_00550120;
  puVar2 = PTR_ignoreEvents_0054a188;
  if (param_2 == 0) {
    cVar1 = *PTR_ignoreEvents_0054a188;
    PTR_PTR_0054867c[0x3e00] = 0;
    pcVar7 = (code *)PTR_showCursor_0054fb44;
    iVar4 = *piVar5;
    if (cVar1 != '\0') {
      *puVar2 = 0;
      goto LAB_0020ef7c;
    }
  }
  else {
    if (PTR_PTR_0054867c[0x3e00] == '\0') {
      iVar4 = *(int *)param_1;
      PTR_PTR_0054867c[0x3e00] = 1;
      iVar3 = *(int *)(param_1 + 4);
      if (((iVar4 + 0x1fU < 0x177) && (-1 < iVar3)) && (iVar3 < 0x115)) {
        if (iVar4 + 0x1fU < 0x1f) {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a74);
        }
        else if (iVar4 < 0x141) {
          if (iVar3 < 0xf1) goto LAB_0020ef24;
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0x3f;
          }
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar4 >> 6) * 4 + 0x1aac);
        }
        else {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a90);
        }
        if (iVar4 != 0xffff) {
          return;
        }
      }
    }
LAB_0020ef24:
    piVar5 = (int *)PTR_qwsServer_00550120;
    iVar4 = *(int *)PTR_qwsServer_00550120;
    if (*PTR_ignoreEvents_0054a188 != '\0') {
LAB_0020ef74:
      pcVar7 = (code *)PTR_showCursor_0054fb44;
LAB_0020ef7c:
      (*pcVar7)();
      (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
      return;
    }
    iVar3 = *(int *)(*(int *)(iVar4 + 0x54) + 8);
    if (*(char *)(*(int *)(iVar4 + 0x54) + 0x10) == '\0') {
      *PTR_ignoreEvents_0054a188 = 0;
    }
    else if (iVar3 != 0 && iVar3 != *(int *)(iVar4 + 0x58)) {
      *PTR_ignoreEvents_0054a188 = 1;
      goto LAB_0020ef74;
    }
  }
  (*(code *)PTR_showCursor_0054fb44)(iVar4);
  puVar2 = PTR_qt_screen_0054fc1c;
  (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
  local_30 = 0;
  local_2c = 0;
  iVar4 = (**(code **)(**(int **)puVar2 + 0x88))();
  if (iVar4 == 0) {
    local_30 = *(undefined4 *)param_1;
    local_2c = *(undefined4 *)(param_1 + 4);
  }
  else {
    piVar6 = *(int **)puVar2;
    local_24 = piVar6[0x10d];
    local_28 = piVar6[0x10c];
    (**(code **)(*piVar6 + 0x68))(&local_20,piVar6,param_1,&local_28);
    local_30 = local_20;
    local_2c = local_1c;
  }
  puVar2 = PTR_PTR_0054867c;
  if ((PTR_PTR_0054867c[0x3e01] == '\0') && (*(int *)(*piVar5 + 0x60) == 0)) {
    piVar5 = *(int **)(PTR_PTR_0054867c + 0x3dd4);
    if ((piVar5 != (int *)0x0) &&
       (iVar4 = (**(code **)(*piVar5 + 0x3c))(piVar5,&local_30,param_2), iVar4 != 0))
    goto LAB_0020f098;
  }
  if ((param_2 & 7U) != 0) {
    puVar2[0x3e01] = 1;
  }
  (*(code *)PTR_sendMouseEventUnfiltered_0054e880)(param_1,param_2);
LAB_0020f098:
  if (((param_2 & 7U) != 0) && (puVar2[0x3e01] != '\0')) {
    PTR_PTR_0054867c[0x3e01] = 0;
  }
  return;
}

--- from 0020efd0 in QWSServer::sendMouseEvent:

/* ==== QWSServer::sendMouseEvent @ 0020eed4 ==== */

/* QWSServer::sendMouseEvent(QPoint const&, int) */

void QWSServer::sendMouseEvent(QPoint *param_1,int param_2)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  code *pcVar7;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  piVar5 = (int *)PTR_qwsServer_00550120;
  puVar2 = PTR_ignoreEvents_0054a188;
  if (param_2 == 0) {
    cVar1 = *PTR_ignoreEvents_0054a188;
    PTR_PTR_0054867c[0x3e00] = 0;
    pcVar7 = (code *)PTR_showCursor_0054fb44;
    iVar4 = *piVar5;
    if (cVar1 != '\0') {
      *puVar2 = 0;
      goto LAB_0020ef7c;
    }
  }
  else {
    if (PTR_PTR_0054867c[0x3e00] == '\0') {
      iVar4 = *(int *)param_1;
      PTR_PTR_0054867c[0x3e00] = 1;
      iVar3 = *(int *)(param_1 + 4);
      if (((iVar4 + 0x1fU < 0x177) && (-1 < iVar3)) && (iVar3 < 0x115)) {
        if (iVar4 + 0x1fU < 0x1f) {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a74);
        }
        else if (iVar4 < 0x141) {
          if (iVar3 < 0xf1) goto LAB_0020ef24;
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0x3f;
          }
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar4 >> 6) * 4 + 0x1aac);
        }
        else {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a90);
        }
        if (iVar4 != 0xffff) {
          return;
        }
      }
    }
LAB_0020ef24:
    piVar5 = (int *)PTR_qwsServer_00550120;
    iVar4 = *(int *)PTR_qwsServer_00550120;
    if (*PTR_ignoreEvents_0054a188 != '\0') {
LAB_0020ef74:
      pcVar7 = (code *)PTR_showCursor_0054fb44;
LAB_0020ef7c:
      (*pcVar7)();
      (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
      return;
    }
    iVar3 = *(int *)(*(int *)(iVar4 + 0x54) + 8);
    if (*(char *)(*(int *)(iVar4 + 0x54) + 0x10) == '\0') {
      *PTR_ignoreEvents_0054a188 = 0;
    }
    else if (iVar3 != 0 && iVar3 != *(int *)(iVar4 + 0x58)) {
      *PTR_ignoreEvents_0054a188 = 1;
      goto LAB_0020ef74;
    }
  }
  (*(code *)PTR_showCursor_0054fb44)(iVar4);
  puVar2 = PTR_qt_screen_0054fc1c;
  (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
  local_30 = 0;
  local_2c = 0;
  iVar4 = (**(code **)(**(int **)puVar2 + 0x88))();
  if (iVar4 == 0) {
    local_30 = *(undefined4 *)param_1;
    local_2c = *(undefined4 *)(param_1 + 4);
  }
  else {
    piVar6 = *(int **)puVar2;
    local_24 = piVar6[0x10d];
    local_28 = piVar6[0x10c];
    (**(code **)(*piVar6 + 0x68))(&local_20,piVar6,param_1,&local_28);
    local_30 = local_20;
    local_2c = local_1c;
  }
  puVar2 = PTR_PTR_0054867c;
  if ((PTR_PTR_0054867c[0x3e01] == '\0') && (*(int *)(*piVar5 + 0x60) == 0)) {
    piVar5 = *(int **)(PTR_PTR_0054867c + 0x3dd4);
    if ((piVar5 != (int *)0x0) &&
       (iVar4 = (**(code **)(*piVar5 + 0x3c))(piVar5,&local_30,param_2), iVar4 != 0))
    goto LAB_0020f098;
  }
  if ((param_2 & 7U) != 0) {
    puVar2[0x3e01] = 1;
  }
  (*(code *)PTR_sendMouseEventUnfiltered_0054e880)(param_1,param_2);
LAB_0020f098:
  if (((param_2 & 7U) != 0) && (puVar2[0x3e01] != '\0')) {
    PTR_PTR_0054867c[0x3e01] = 0;
  }
  return;
}


############ SYMBOL down_key ############

=== ref(s) to down_key @ 004e1aac ===
--- from 0020f260 in QWSServer::sendMouseEvent:

/* ==== QWSServer::sendMouseEvent @ 0020eed4 ==== */

/* QWSServer::sendMouseEvent(QPoint const&, int) */

void QWSServer::sendMouseEvent(QPoint *param_1,int param_2)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  code *pcVar7;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  piVar5 = (int *)PTR_qwsServer_00550120;
  puVar2 = PTR_ignoreEvents_0054a188;
  if (param_2 == 0) {
    cVar1 = *PTR_ignoreEvents_0054a188;
    PTR_PTR_0054867c[0x3e00] = 0;
    pcVar7 = (code *)PTR_showCursor_0054fb44;
    iVar4 = *piVar5;
    if (cVar1 != '\0') {
      *puVar2 = 0;
      goto LAB_0020ef7c;
    }
  }
  else {
    if (PTR_PTR_0054867c[0x3e00] == '\0') {
      iVar4 = *(int *)param_1;
      PTR_PTR_0054867c[0x3e00] = 1;
      iVar3 = *(int *)(param_1 + 4);
      if (((iVar4 + 0x1fU < 0x177) && (-1 < iVar3)) && (iVar3 < 0x115)) {
        if (iVar4 + 0x1fU < 0x1f) {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a74);
        }
        else if (iVar4 < 0x141) {
          if (iVar3 < 0xf1) goto LAB_0020ef24;
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0x3f;
          }
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar4 >> 6) * 4 + 0x1aac);
        }
        else {
          iVar4 = *(int *)(PTR_UINT_005486a0 + (iVar3 / 0x28) * 4 + 0x1a90);
        }
        if (iVar4 != 0xffff) {
          return;
        }
      }
    }
LAB_0020ef24:
    piVar5 = (int *)PTR_qwsServer_00550120;
    iVar4 = *(int *)PTR_qwsServer_00550120;
    if (*PTR_ignoreEvents_0054a188 != '\0') {
LAB_0020ef74:
      pcVar7 = (code *)PTR_showCursor_0054fb44;
LAB_0020ef7c:
      (*pcVar7)();
      (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
      return;
    }
    iVar3 = *(int *)(*(int *)(iVar4 + 0x54) + 8);
    if (*(char *)(*(int *)(iVar4 + 0x54) + 0x10) == '\0') {
      *PTR_ignoreEvents_0054a188 = 0;
    }
    else if (iVar3 != 0 && iVar3 != *(int *)(iVar4 + 0x58)) {
      *PTR_ignoreEvents_0054a188 = 1;
      goto LAB_0020ef74;
    }
  }
  (*(code *)PTR_showCursor_0054fb44)(iVar4);
  puVar2 = PTR_qt_screen_0054fc1c;
  (*(code *)PTR_screenSaverWake_0054fa20)(*piVar5);
  local_30 = 0;
  local_2c = 0;
  iVar4 = (**(code **)(**(int **)puVar2 + 0x88))();
  if (iVar4 == 0) {
    local_30 = *(undefined4 *)param_1;
    local_2c = *(undefined4 *)(param_1 + 4);
  }
  else {
    piVar6 = *(int **)puVar2;
    local_24 = piVar6[0x10d];
    local_28 = piVar6[0x10c];
    (**(code **)(*piVar6 + 0x68))(&local_20,piVar6,param_1,&local_28);
    local_30 = local_20;
    local_2c = local_1c;
  }
  puVar2 = PTR_PTR_0054867c;
  if ((PTR_PTR_0054867c[0x3e01] == '\0') && (*(int *)(*piVar5 + 0x60) == 0)) {
    piVar5 = *(int **)(PTR_PTR_0054867c + 0x3dd4);
    if ((piVar5 != (int *)0x0) &&
       (iVar4 = (**(code **)(*piVar5 + 0x3c))(piVar5,&local_30,param_2), iVar4 != 0))
    goto LAB_0020f098;
  }
  if ((param_2 & 7U) != 0) {
    puVar2[0x3e01] = 1;
  }
  (*(code *)PTR_sendMouseEventUnfiltered_0054e880)(param_1,param_2);
LAB_0020f098:
  if (((param_2 & 7U) != 0) && (puVar2[0x3e01] != '\0')) {
    PTR_PTR_0054867c[0x3e01] = 0;
  }
  return;
}

