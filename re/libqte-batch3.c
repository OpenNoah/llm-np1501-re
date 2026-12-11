
/* ==== QWSDisplayData::fillQueue @ 001bb6a0 ==== */

/* QWSDisplayData::fillQueue() */

void __thiscall QWSDisplayData::fillQueue(QWSDisplayData *this)

{
  code *pcVar1;
  undefined *puVar2;
  int *piVar3;
  uint uVar4;
  uint *puVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  int *piVar12;
  undefined4 uVar13;
  undefined *puVar14;
  int *piVar15;
  uint *puVar16;
  QWSDisplayData *pQVar17;
  code *pcVar18;
  undefined1 auStack_88 [4];
  undefined1 auStack_84 [4];
  undefined1 auStack_80 [4];
  undefined *local_7c;
  int local_78;
  undefined *local_74;
  int local_70;
  undefined *local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  undefined1 auStack_54 [4];
  int *local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_38;
  int local_34;
  undefined **local_30;
  
  (*(code *)PTR_processEventQueue_00548cac)();
  piVar3 = (int *)(*(code *)PTR_readMore_0054fff4)(this);
  pcVar18 = (code *)PTR_operator_new_00549ef4;
  pcVar1 = (code *)PTR_qt_setMaxWindowRect_0054df88;
  piVar9 = (int *)PTR_qt_screen_0054fc1c;
  do {
    while( true ) {
      if (piVar3 == (int *)0x0) {
        PTR_qt_screen_0054fc1c = (undefined *)piVar9;
        PTR_qt_setMaxWindowRect_0054df88 = pcVar1;
        PTR_operator_new_00549ef4 = pcVar18;
        return;
      }
      iVar7 = piVar3[1];
      PTR_operator_new_00549ef4 = pcVar18;
      PTR_qt_setMaxWindowRect_0054df88 = pcVar1;
      PTR_qt_screen_0054fc1c = (undefined *)piVar9;
      if (iVar7 == 1) {
        *(int **)(this + 0x38) = piVar3;
        return;
      }
      if (iVar7 != 6) break;
      puVar16 = *(uint **)(this + 0x5c);
      pQVar17 = this + 0x5c;
      if (1 < *puVar16) {
        *puVar16 = *puVar16 - 1;
        puVar16 = (uint *)(*pcVar18)(0xc);
        puVar2 = PTR_operator_new_00549ef4;
        *puVar16 = 1;
        iVar7 = *(int *)(this + 0x5c);
        uVar4 = (*(code *)puVar2)(0xc);
        puVar16[1] = uVar4;
        *(uint *)uVar4 = uVar4;
        *(uint *)(uVar4 + 4) = uVar4;
        piVar15 = *(int **)(iVar7 + 4);
        puVar16[2] = 0;
        uVar4 = puVar16[1];
        piVar9 = (int *)*piVar15;
        while (piVar15 != piVar9) {
          piVar10 = (int *)*piVar9;
          puVar5 = (uint *)(*(code *)PTR_operator_new_00549ef4)(0xc);
          uVar8 = *(uint *)(uVar4 + 4);
          puVar5[2] = piVar9[2];
          puVar5[1] = uVar8;
          uVar8 = puVar16[2];
          piVar9 = *(int **)(uVar4 + 4);
          *puVar5 = uVar4;
          *(uint **)(uVar4 + 4) = puVar5;
          puVar16[2] = uVar8 + 1;
          *piVar9 = (int)puVar5;
          piVar9 = piVar10;
        }
        uVar4 = *puVar16;
        *(uint **)pQVar17 = puVar16;
        puVar2 = PTR_operator_new_00549ef4;
        if (1 < uVar4) {
          *puVar16 = uVar4 - 1;
          puVar6 = (undefined4 *)(*(code *)puVar2)(0xc);
          puVar2 = PTR_operator_new_00549ef4;
          *puVar6 = 1;
          iVar11 = *(int *)pQVar17;
          iVar7 = (*(code *)puVar2)(0xc);
          puVar6[1] = iVar7;
          *(int *)iVar7 = iVar7;
          *(int *)(iVar7 + 4) = iVar7;
          piVar15 = *(int **)(iVar11 + 4);
          puVar6[2] = 0;
          iVar7 = puVar6[1];
          piVar9 = (int *)*piVar15;
          while (piVar15 != piVar9) {
            piVar12 = (int *)*piVar9;
            piVar10 = (int *)(*(code *)PTR_operator_new_00549ef4)(0xc);
            iVar11 = *(int *)(iVar7 + 4);
            piVar10[2] = piVar9[2];
            piVar10[1] = iVar11;
            iVar11 = puVar6[2];
            piVar9 = *(int **)(iVar7 + 4);
            *piVar10 = iVar7;
            *(int **)(iVar7 + 4) = piVar10;
            puVar6[2] = iVar11 + 1;
            *piVar9 = (int)piVar10;
            piVar9 = piVar12;
          }
          *(undefined4 **)pQVar17 = puVar6;
        }
      }
      iVar11 = *(int *)(*(int *)pQVar17 + 4);
      piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0xc);
      iVar7 = *(int *)(iVar11 + 4);
      piVar9[2] = piVar3[8];
      piVar9[1] = iVar7;
      uVar4 = puVar16[2];
      piVar15 = *(int **)(iVar11 + 4);
      pcVar18 = *(code **)(*piVar3 + 4);
      *piVar9 = iVar11;
      *(int **)(iVar11 + 4) = piVar9;
      puVar16[2] = uVar4 + 1;
      *piVar15 = (int)piVar9;
      (*pcVar18)(piVar3);
      piVar3 = (int *)(*(code *)PTR_readMore_0054fff4)(this);
      pcVar18 = (code *)PTR_operator_new_00549ef4;
      pcVar1 = (code *)PTR_qt_setMaxWindowRect_0054df88;
      piVar9 = (int *)PTR_qt_screen_0054fc1c;
    }
    if (iVar7 == 2) {
      if (*piVar9 == 0) {
LAB_001bbafc:
        (**(code **)(*piVar3 + 4))(piVar3);
      }
      else {
        piVar15 = *(int **)(this + 0x3c);
        if (piVar15 != (int *)0x0) {
          if ((*(int *)piVar15[5] == *(int *)piVar3[5]) && (piVar15[0xb] == piVar3[0xb])) {
            if (*(int *)(this + 0x60) == 1) {
              (*(code *)PTR_append_0054d92c)(this + 0x18,piVar15);
            }
            else {
              (**(code **)(*piVar15 + 4))(piVar15);
            }
          }
          else {
            (*(code *)PTR_append_0054d92c)(this + 0x18,piVar15);
            *(undefined4 *)(this + 0x60) = 0;
          }
        }
        piVar9 = (int *)*piVar9;
        local_60 = piVar9[0x10d];
        local_64 = piVar9[0x10c];
        local_58 = piVar3[10];
        local_5c = piVar3[9];
        (**(code **)(*piVar9 + 0x68))(&local_38,piVar9,&local_5c,&local_64);
        local_5c = local_38;
        local_58 = local_34;
        piVar3[9] = local_38;
        *(int **)(this + 0x3c) = piVar3;
        piVar3[10] = local_34;
        *(int *)(this + 0x60) = *(int *)(this + 0x60) + 1;
      }
    }
    else if (iVar7 == 5) {
      if ((piVar3[10] & 1U) == 0) {
        if ((*(int *)(this + 0x50) == *(int *)piVar3[5]) &&
           (((*(int *)(this + 0x48) != 0 || (*(int *)(this + 0x4c) != 0)) &&
            (iVar7 = 0, 0 < piVar3[9])))) {
          do {
            (*(code *)PTR_moveBy_0054cd40)
                      (iVar7 * 0x10 + piVar3[0xb],*(undefined4 *)(this + 0x48),
                       *(undefined4 *)(this + 0x4c));
            iVar7 = iVar7 + 1;
          } while (iVar7 < piVar3[9]);
          iVar7 = *(int *)(this + 0x40);
        }
        else {
          iVar7 = *(int *)(this + 0x40);
        }
        if (iVar7 == 0) {
          *(int **)(this + 0x40) = piVar3;
        }
        else {
          if (*(int *)piVar3[5] != **(int **)(iVar7 + 0x14)) goto LAB_001bb740;
          (*(code *)PTR_QRegion_005492f8)(auStack_88);
          (*(code *)PTR_setRects_005500c0)(auStack_88,piVar3[0xb],piVar3[9]);
          (*(code *)PTR_QRegion_005492f8)(auStack_84);
          (*(code *)PTR_setRects_005500c0)
                    (auStack_84,*(undefined4 *)(*(int *)(this + 0x40) + 0x2c),
                     *(undefined4 *)(*(int *)(this + 0x40) + 0x24));
          (*(code *)PTR_operator__0054c884)(auStack_80,auStack_88,auStack_84);
          piVar9 = *(int **)(this + 0x40);
          local_30 = &local_6c;
          pcVar18 = *(code **)(*piVar9 + 8);
          (*(code *)PTR_rects_00551600)(local_30,auStack_80);
          uVar13 = *(undefined4 *)(local_68 + 4);
          (*(code *)PTR_rects_00551600)(&local_74,auStack_80);
          (*pcVar18)(piVar9,uVar13,*(uint *)(local_70 + 8) & 0xfffffff0,1);
          puVar14 = PTR_vtable_00548f88 + 8;
          local_74 = puVar14;
          (*(code *)PTR__QGArray_0054a964)(&local_74);
          local_6c = puVar14;
          (*(code *)PTR__QGArray_0054a964)(local_30);
          iVar7 = *(int *)(this + 0x40);
          (*(code *)PTR_rects_00551600)(&local_7c,auStack_80);
          puVar2 = PTR__QGArray_0054a964;
          *(uint *)(iVar7 + 0x24) = *(uint *)(local_78 + 8) >> 4;
          local_7c = puVar14;
          (*(code *)puVar2)(&local_7c);
          (**(code **)(*piVar3 + 4))(piVar3);
          (*(code *)PTR__QRegion_00551a34)(auStack_80);
          (*(code *)PTR__QRegion_00551a34)(auStack_84);
          (*(code *)PTR__QRegion_00551a34)(auStack_88);
        }
      }
      else {
        *(int **)(this + 0x44) = piVar3;
        *(undefined4 *)(this + 0x4c) = 0;
        *(undefined4 *)(this + 0x48) = 0;
        *(undefined4 *)(this + 0x50) = 0;
      }
    }
    else if (iVar7 == 0xc) {
      if (PTR_PTR_0054867c[0x3a14] == '\0') {
        local_48 = piVar3[10];
        local_4c = piVar3[9];
        local_44 = piVar3[0xb];
        local_40 = piVar3[0xc];
        PTR_PTR_0054867c[0x3a14] = 1;
        (*pcVar1)(&local_4c);
        goto LAB_001bbafc;
      }
LAB_001bb740:
      (*(code *)PTR_append_0054d92c)(this + 0x18,piVar3);
    }
    else if (iVar7 == 3) {
      if ((*(int *)(this + 0x10) == 0) ||
         (pQVar17 = this + 0x18, *(int *)(this + 0x10) != piVar3[8])) goto LAB_001bb740;
      (*(code *)PTR_QGListIterator_0054fc88)(auStack_54,pQVar17);
      if (local_50 != (int *)0x0) {
        iVar7 = *local_50;
        while (iVar7 != 0) {
          (*(code *)PTR_operator___0054d810)(auStack_54);
          if ((*(int *)(iVar7 + 4) == 3) && (*(int *)(iVar7 + 0x20) == *(int *)(this + 0x10))) {
            (*(code *)PTR_removeRef_00549620)(pQVar17,iVar7);
          }
          (*(code *)PTR_operator___0054d810)(auStack_54);
          if (local_50 == (int *)0x0) break;
          iVar7 = *local_50;
        }
      }
      (*(code *)PTR_append_0054d92c)(pQVar17,piVar3);
      puVar2 = PTR__QGListIterator_00548818;
      *(undefined4 *)(this + 0x10) = 0;
      (*(code *)puVar2)(auStack_54);
    }
    else {
      if ((iVar7 != 0xd) || ((char)piVar3[8] == '\0')) goto LAB_001bb740;
      *(int **)(this + 0x54) = piVar3;
    }
    piVar3 = (int *)(*(code *)PTR_readMore_0054fff4)(this);
    pcVar18 = (code *)PTR_operator_new_00549ef4;
    pcVar1 = (code *)PTR_qt_setMaxWindowRect_0054df88;
    piVar9 = (int *)PTR_qt_screen_0054fc1c;
  } while( true );
}


/* ==== QWSDisplay::setIdentity @ 001bfb34 ==== */

/* QWSDisplay::setIdentity(QString const&) */

void __thiscall QWSDisplay::setIdentity(QWSDisplay *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined *local_58;
  int local_54;
  undefined *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined1 local_40;
  int *local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  int *local_2c;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_vtable_0054ccf4;
  local_2c = *(int **)PTR_shared_null_0054e894;
  local_50 = PTR_vtable_0054ccf4 + 8;
  local_4c = 0x15;
  local_48 = 4;
  local_3c = &local_30;
  local_44 = 0xffffffff;
  local_40 = 0;
  local_38 = 0;
  local_34 = 0;
  if (local_2c == (int *)0x0) {
    local_2c = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar3 = PTR_operator__0054cdd4;
  *local_2c = *local_2c + 1;
  (*(code *)puVar3)(&local_2c,param_1);
  iVar5 = local_2c[3] << 1;
  local_30 = iVar5;
  (*(code *)PTR_QGArray_00550dfc)(&local_58,iVar5);
  uVar6 = *(undefined4 *)(local_54 + 4);
  if (local_2c == (int *)0x0) {
    puVar3 = PTR_null_00550c74;
  }
  else {
    puVar3 = (undefined *)local_2c[1];
  }
  puVar4 = PTR_vtable_0054946c + 8;
  local_58 = puVar4;
  (*(code *)PTR_memcpy_0054b4dc)(uVar6,puVar3,local_30);
  (*(code *)PTR_setData_0054d1c4)(&local_50,uVar6,iVar5,1);
  local_58 = puVar4;
  (*(code *)PTR__QGArray_0054a964)(&local_58);
  if (*(int *)(*(int *)this + 0x14) == 0) {
    (*(code *)PTR_set_identity_0054ea60)(*(undefined4 *)PTR_qwsServer_00550120,&local_50);
  }
  else {
    (*(code *)PTR_write_00551124)(&local_50);
  }
  local_50 = puVar1 + 8;
  iVar5 = *local_2c;
  *local_2c = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_2c == *(int **)puVar2) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  local_50 = PTR_vtable_0054b9a8 + 8;
  (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_50);
  return;
}


/* ==== QWSDisplay::sendIMMouseEvent @ 001c5960 ==== */

/* QWSDisplay::sendIMMouseEvent(int, bool) */

void __thiscall QWSDisplay::sendIMMouseEvent(QWSDisplay *this,int param_1,bool param_2)

{
  undefined *local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 auStack_18 [4];
  uint local_14;
  int local_10;
  
  local_34 = 0x1b;
  local_2c = 0xffffffff;
  local_14 = param_2 ^ 1;
  local_30 = 0xc;
  local_38 = PTR_vtable_0054a40c + 8;
  local_24 = auStack_18;
  local_28 = 0;
  local_20 = 0;
  local_1c = 0;
  local_10 = param_1;
  if (*(int *)(*(int *)this + 0x14) == 0) {
    (*(code *)PTR_send_im_mouse_0054cd0c)(*(undefined4 *)PTR_qwsServer_00550120,&local_38);
  }
  else {
    (*(code *)PTR_write_00551124)(&local_38,*(int *)(*(int *)this + 0x14));
  }
  local_38 = PTR_vtable_0054b9a8 + 8;
  (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_38);
  return;
}


/* ==== QWSDisplay::playSoundFile @ 001c68c0 ==== */

/* QWSDisplay::playSoundFile(QString const&) */

void __thiscall QWSDisplay::playSoundFile(QWSDisplay *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 auStack_20 [4];
  int *local_1c;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_vtable_0054a954;
  local_1c = *(int **)PTR_shared_null_0054e894;
  local_40 = PTR_vtable_0054a954 + 8;
  local_3c = 0x11;
  local_38 = 4;
  local_2c = auStack_20;
  local_34 = 0xffffffff;
  local_30 = 0;
  local_28 = 0;
  local_24 = 0;
  if (local_1c == (int *)0x0) {
    local_1c = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  iVar4 = *(int *)param_1;
  *local_1c = *local_1c + 1;
  if (iVar4 == 0) {
    puVar3 = PTR_null_00550c74;
  }
  else {
    puVar3 = *(undefined **)(iVar4 + 4);
  }
  (*(code *)PTR_setData_0054f18c)(&local_40,puVar3,*(int *)(iVar4 + 0xc) << 1,1);
  if (*(int *)(*(int *)this + 0x14) == 0) {
    (*(code *)PTR_qt_server_enqueue_005499d8)(&local_40);
  }
  else {
    (*(code *)PTR_write_00551124)(&local_40);
  }
  local_40 = puVar1 + 8;
  iVar4 = *local_1c;
  *local_1c = iVar4 + -1;
  if (iVar4 + -1 == 0) {
    if (local_1c == *(int **)puVar2) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  local_40 = PTR_vtable_0054b9a8 + 8;
  (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_40);
  return;
}


/* ==== QWSDisplay::nameRegion @ 001c6e24 ==== */

/* QWSDisplay::nameRegion(int, QString const&, QString const&) */

void __thiscall
QWSDisplay::nameRegion(QWSDisplay *this,int param_1,QString *param_2,QString *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined *puVar5;
  int iVar6;
  undefined *local_68;
  int local_64;
  undefined *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 local_50;
  int *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int local_40;
  int local_3c;
  int local_38;
  int *local_34;
  int *local_30 [2];
  
  puVar3 = PTR_shared_null_0054e894;
  puVar2 = PTR_vtable_0054e0a4;
  local_30[0] = *(int **)PTR_shared_null_0054e894;
  local_60 = PTR_vtable_0054e0a4 + 8;
  local_5c = 0x14;
  local_58 = 0xc;
  local_4c = &local_40;
  local_54 = 0xffffffff;
  local_50 = 0;
  local_48 = 0;
  local_44 = 0;
  if (local_30[0] == (int *)0x0) {
    local_34 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
    local_30[0] = *(int **)puVar3;
    *local_34 = *local_34 + 1;
    if (local_30[0] == (int *)0x0) {
      local_30[0] = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      iVar4 = *local_30[0];
    }
    else {
      iVar4 = *local_30[0];
    }
  }
  else {
    iVar4 = *local_30[0] + 1;
    *local_30[0] = iVar4;
    local_34 = local_30[0];
  }
  puVar1 = PTR_operator__0054cdd4;
  *local_30[0] = iVar4 + 1;
  local_40 = param_1;
  (*(code *)puVar1)(&local_34,param_2);
  (*(code *)PTR_operator__0054cdd4)(local_30,param_3);
  local_3c = local_34[3] * 2;
  local_38 = local_30[0][3] * 2;
  iVar6 = local_3c + local_38;
  (*(code *)PTR_QGArray_00550dfc)(&local_68,iVar6);
  puVar1 = PTR_vtable_0054946c;
  iVar4 = *(int *)(local_64 + 4);
  if (local_34 == (int *)0x0) {
    puVar5 = PTR_null_00550c74;
  }
  else {
    puVar5 = (undefined *)local_34[1];
  }
  local_68 = PTR_vtable_0054946c + 8;
  (*(code *)PTR_memcpy_0054b4dc)(iVar4,puVar5,local_3c);
  if (local_30[0] == (int *)0x0) {
    puVar5 = PTR_null_00550c74;
  }
  else {
    puVar5 = (undefined *)local_30[0][1];
  }
  (*(code *)PTR_memcpy_0054b4dc)(iVar4 + local_3c,puVar5,local_38);
  (*(code *)PTR_setData_00548ea4)(&local_60,iVar4,iVar6,1);
  local_68 = puVar1 + 8;
  (*(code *)PTR__QGArray_0054a964)(&local_68);
  if (*(int *)(*(int *)this + 0x14) == 0) {
    (*(code *)PTR_name_region_00549b90)(*(undefined4 *)PTR_qwsServer_00550120,&local_60);
  }
  else {
    (*(code *)PTR_write_00551124)(&local_60);
  }
  local_60 = puVar2 + 8;
  iVar4 = *local_30[0];
  *local_30[0] = iVar4 + -1;
  if (iVar4 + -1 == 0) {
    if (local_30[0] == *(int **)puVar3) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  iVar4 = *local_34;
  *local_34 = iVar4 + -1;
  if (iVar4 + -1 == 0) {
    if (local_34 == *(int **)puVar3) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  local_60 = PTR_vtable_0054b9a8 + 8;
  (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_60);
  return;
}


/* ==== QWSDisplayData::init @ 001c7630 ==== */

/* QWSDisplayData::init() */

void __thiscall QWSDisplayData::init(QWSDisplayData *this)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  undefined *puVar4;
  undefined4 uVar5;
  char *pcVar6;
  undefined *puVar7;
  int iVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  undefined *local_b4;
  int local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  int local_a4;
  int local_a0;
  undefined *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  int local_7c;
  int *local_78;
  undefined1 auStack_74 [36];
  undefined4 local_50;
  
  puVar4 = PTR_qws_qtePipeFilename_0054f45c;
  *(undefined4 *)(this + 0x38) = 0;
  *(undefined4 *)(this + 0x44) = 0;
  *(undefined4 *)(this + 0x3c) = 0;
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x54) = 0;
  *(undefined4 *)(this + 0x58) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 0x10) = 0;
  *(undefined4 *)(this + 0xc) = 0xffffffff;
  (*(code *)puVar4)(&local_b8);
  uVar1 = (*(code *)PTR_latin1_0054f874)(&local_b8);
  uVar1 = (*(code *)PTR_ftok_0054cfb8)(uVar1,0x6d);
  puVar11 = (undefined4 *)PTR_shared_null_0054e894;
  piVar3 = *(int **)(this + 0x14);
  if (piVar3 == (int *)0x0) {
    iVar10 = (*(code *)PTR_initLock_00551a4c)(&local_b8,1);
    if (iVar10 == 0) {
      (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x420);
    }
    puVar4 = PTR_latin1_0054f874;
    *(undefined4 *)(this + 8) = 0x8000;
    uVar1 = (*(code *)puVar4)(&local_b8);
    uVar1 = (*(code *)PTR_ftok_0054cfb8)(uVar1,0x6d);
    iVar10 = (*(code *)PTR_shmget_0054e198)(uVar1,*(undefined4 *)(this + 8),0x380);
    *(int *)(this + 0xc) = iVar10;
    if (iVar10 < 0) {
      (*(code *)PTR_perror_0055050c)(PTR_UINT_005486a0 + 0x4a0);
    }
    iVar10 = (*(code *)PTR_shmat_00548a3c)(*(undefined4 *)(this + 0xc),0,0);
    *(int *)(this + 4) = iVar10;
    if (iVar10 == -1) {
      (*(code *)PTR_perror_0055050c)(PTR_UINT_005486a0 + 0x4c8);
    }
    (*(code *)PTR_memset_0054a00c)(*(undefined4 *)(this + 4),0,*(undefined4 *)(this + 8));
    puVar11 = (undefined4 *)PTR_shared_null_0054e894;
    piVar3 = (int *)(*(code *)PTR_qt_get_screen_0054df6c)
                              (*(undefined4 *)PTR_qws_display_id_005493f8,
                               *(undefined4 *)PTR_qws_display_spec_0054cd10);
    (**(code **)(*piVar3 + 8))(piVar3);
    local_78 = (int *)*puVar11;
    local_9c = PTR_vtable_0054ccf4 + 8;
    local_98 = 0x15;
    local_88 = &local_7c;
    local_94 = 4;
    local_90 = 0xffffffff;
    local_8c = 0;
    local_84 = 0;
    local_80 = 0;
    if (local_78 == (int *)0x0) {
      local_78 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
    }
    puVar4 = PTR_QString_0054a6ec;
    uVar1 = *(undefined4 *)(PTR_PTR_0054867c + 0x39ec);
    *local_78 = *local_78 + 1;
    (*(code *)puVar4)(&local_c0,uVar1);
    (*(code *)PTR_operator__0054cdd4)(&local_78,&local_c0);
    puVar4 = PTR_vtable_0054946c;
    iVar10 = local_78[3] << 1;
    local_7c = iVar10;
    (*(code *)PTR_QGArray_00550dfc)(&local_b4,iVar10);
    local_b4 = puVar4 + 8;
    uVar1 = *(undefined4 *)(local_b0 + 4);
    if (local_78 == (int *)0x0) {
      puVar7 = PTR_null_00550c74;
    }
    else {
      puVar7 = (undefined *)local_78[1];
    }
    (*(code *)PTR_memcpy_0054b4dc)(uVar1,puVar7,local_7c);
    (*(code *)PTR_setData_0054d1c4)(&local_9c,uVar1,iVar10,1);
    local_b4 = puVar4 + 8;
    (*(code *)PTR__QGArray_0054a964)(&local_b4);
    iVar10 = *local_c0;
    *local_c0 = iVar10 + -1;
    if (iVar10 + -1 == 0) {
      if (local_c0 == (int *)*puVar11) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR_qt_server_enqueue_005499d8)(&local_9c);
    goto LAB_001c7940;
  }
  (**(code **)(*piVar3 + 0x84))(piVar3,&local_b8);
  local_78 = (int *)*puVar11;
  local_9c = PTR_vtable_0054ccf4 + 8;
  local_98 = 0x15;
  local_88 = &local_7c;
  local_94 = 4;
  local_90 = 0xffffffff;
  local_8c = 0;
  local_84 = 0;
  local_80 = 0;
  if (local_78 == (int *)0x0) {
    local_78 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar4 = PTR_QString_0054a6ec;
  uVar5 = *(undefined4 *)(PTR_PTR_0054867c + 0x39ec);
  *local_78 = *local_78 + 1;
  (*(code *)puVar4)(&local_bc,uVar5);
  (*(code *)PTR_operator__0054cdd4)(&local_78,&local_bc);
  puVar4 = PTR_vtable_0054946c;
  iVar10 = local_78[3] << 1;
  local_7c = iVar10;
  (*(code *)PTR_QGArray_00550dfc)(&local_b4,iVar10);
  local_b4 = puVar4 + 8;
  uVar5 = *(undefined4 *)(local_b0 + 4);
  if (local_78 == (int *)0x0) {
    puVar7 = PTR_null_00550c74;
  }
  else {
    puVar7 = (undefined *)local_78[1];
  }
  (*(code *)PTR_memcpy_0054b4dc)(uVar5,puVar7,local_7c);
  (*(code *)PTR_setData_0054d1c4)(&local_9c,uVar5,iVar10,1);
  local_b4 = puVar4 + 8;
  (*(code *)PTR__QGArray_0054a964)(&local_b4);
  iVar10 = *local_bc;
  *local_bc = iVar10 + -1;
  if (iVar10 + -1 == 0) {
    if (local_bc == (int *)*puVar11) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
    if (*(int *)(this + 0x14) == 0) goto LAB_001c7b88;
LAB_001c7848:
    (*(code *)PTR_write_00551124)(&local_9c);
  }
  else {
    if (*(int *)(this + 0x14) != 0) goto LAB_001c7848;
LAB_001c7b88:
    (*(code *)PTR_qt_server_enqueue_005499d8)(&local_9c);
  }
  (*(code *)PTR_waitForConnection_0054d7dc)(this);
  puVar4 = PTR_qws_display_spec_0054cd10;
  iVar10 = *(int *)(this + 0x38);
  pcVar6 = *(char **)PTR_qws_display_spec_0054cd10;
  *(undefined4 *)PTR_qws_client_id_005488dc = *(undefined4 *)(iVar10 + 0x28);
  if (*pcVar6 == ':') {
    *(undefined4 *)puVar4 = *(undefined4 *)(iVar10 + 0x2c);
  }
  iVar10 = (*(code *)PTR_initLock_00551a4c)(&local_b8,0);
  if (iVar10 == 0) {
    (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x420);
  }
  iVar10 = (*(code *)PTR_shmget_0054e198)(uVar1,0,0);
  if (iVar10 == -1) {
    puVar4 = PTR_UINT_005486a0 + 0x438;
  }
  else {
    iVar2 = (*(code *)PTR_shmctl_0054b074)(iVar10,2,auStack_74);
    if (iVar2 == -1) {
      (*(code *)PTR_qFatal_0054fa64)(PTR_UINT_005486a0 + 0x458);
    }
    puVar7 = PTR_shmat_00548a3c;
    *(undefined4 *)(this + 8) = local_50;
    iVar10 = (*(code *)puVar7)(iVar10,0,0);
    *(int *)(this + 4) = iVar10;
    if (iVar10 != -1) {
      (*(code *)PTR_qt_get_screen_0054df6c)
                (*(undefined4 *)PTR_qws_display_id_005493f8,*(undefined4 *)puVar4);
LAB_001c7940:
      local_9c = PTR_vtable_0054ccf4 + 8;
      iVar10 = *local_78;
      *local_78 = iVar10 + -1;
      if (iVar10 + -1 == 0) {
        if (local_78 == (int *)*puVar11) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      local_9c = PTR_vtable_0054b9a8 + 8;
      (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_9c);
      puVar4 = PTR_qt_screen_0054fc1c;
      local_a0 = *(int *)(*(int *)PTR_qt_screen_0054fc1c + 0x424) + -1;
      local_a4 = *(int *)(*(int *)PTR_qt_screen_0054fc1c + 0x41c) + -1;
      local_ac = 0;
      local_a8 = 0;
      (*(code *)PTR_qt_setMaxWindowRect_0054df88)(&local_ac);
      iVar10 = (**(code **)(**(int **)puVar4 + 0x14))
                         (*(int **)puVar4,*(int *)(this + 4) + *(int *)(this + 8),
                          *(int *)(this + 0x14) == 0);
      iVar10 = *(int *)(this + 8) - iVar10;
      iVar2 = *(int *)(this + 4);
      puVar9 = (undefined4 *)(iVar10 + -0xc + iVar2);
      *(int *)PTR_qt_last_x_00551284 = iVar2 + iVar10 + -4;
      puVar4 = PTR_qt_next_pixmap_id_0054e6d8;
      iVar8 = *(int *)(this + 0x14);
      *(int *)PTR_qt_last_y_0054e14c = iVar2 + iVar10 + -8;
      *(undefined4 **)puVar4 = puVar9;
      *(int *)(this + 8) = iVar10 + -0xc;
      if (iVar8 == 0) {
        *puVar9 = 1;
      }
      uVar1 = (*(code *)PTR_operator_new_00549ef4)(0xc);
      (*(code *)PTR_QMemoryManager_00550044)(uVar1);
      puVar4 = PTR_operator_new_00549ef4;
      *(undefined4 *)PTR_memorymanager_0054e114 = uVar1;
      uVar1 = (*(code *)puVar4)(0x28);
      (*(code *)PTR_QWSRegionManager_00550cdc)(uVar1,&local_b8,*(int *)(this + 0x14) != 0);
      *(undefined4 *)this = uVar1;
      if (*(int **)(this + 0x14) != (int *)0x0) {
        (**(code **)(**(int **)(this + 0x14) + 0x4c))();
      }
      iVar10 = *local_b8;
      *local_b8 = iVar10 + -1;
      if (iVar10 + -1 == 0) {
        if (local_b8 == (int *)*puVar11) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      return;
    }
    puVar4 = PTR_UINT_005486a0 + 0x47c;
  }
  (*(code *)PTR_perror_0055050c)(puVar4);
  (*(code *)PTR_exit_0054a870)(1);
  return;
}


/* ==== QWidget::setIconText @ 001e8e48 ==== */

/* QWidget::setIconText(QString const&) */

void __thiscall QWidget::setIconText(QWidget *this,QString *param_1)

{
  (*(code *)PTR_createTLExtra_0054bbd8)();
                    /* WARNING: Could not recover jumptable at 0x001e8e9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator__0054cdd4)(*(int *)(*(int *)(this + 0x70) + 0x14) + 4,param_1);
  return;
}


/* ==== QWidget::setBackgroundPixmapDirect @ 001e9f70 ==== */

/* QWidget::setBackgroundPixmapDirect(QPixmap const&) */

void __thiscall QWidget::setBackgroundPixmapDirect(QWidget *this,QPixmap *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [12];
  int local_24;
  
  (*(code *)PTR_QPixmap_0054adc8)(auStack_40);
  if ((*(int *)(this + 0x70) != 0) && (*(int *)(*(int *)(this + 0x70) + 8) != 0)) {
    (*(code *)PTR_operator__005498dc)(auStack_40);
  }
  puVar1 = PTR_PTR_0054867c;
  if ((*(int *)(PTR_PTR_0054867c + 0x3c68) == 0) &&
     ((*(int *)(param_1 + 0xc) == 0 || (*(int *)(*(int *)(param_1 + 0xc) + 4) == 0)))) {
    if ((*(int *)(this + 0x70) != 0) &&
       (piVar4 = *(int **)(*(int *)(this + 0x70) + 8), piVar4 != (int *)0x0)) {
      (**(code **)(*piVar4 + 4))();
      *(undefined4 *)(*(int *)(this + 0x70) + 8) = 0;
      goto LAB_001ea128;
    }
  }
  else {
    (*(code *)PTR_QPixmap_00551078)(auStack_30,param_1);
    if ((local_24 != 0) && ((*(int *)(local_24 + 4) != 0 && (*(short *)(local_24 + 0xc) == 1)))) {
      iVar5 = (*(code *)PTR_defaultDepth_005497ac)();
      if (1 < iVar5) {
        local_58 = *(undefined4 *)(*(int *)(param_1 + 0xc) + 4);
        local_54 = *(undefined4 *)(*(int *)(param_1 + 0xc) + 8);
        (*(code *)PTR_QPixmap_0054e948)(auStack_50,&local_58,0xffffffff,0);
        (*(code *)PTR_operator__005498dc)(auStack_30,auStack_50);
        (*(code *)PTR__QPixmap_00551cf4)(auStack_50);
        (*(code *)PTR_bitBlt_0054f4a0)
                  (auStack_30,0,0,param_1,0,0,*(undefined4 *)(local_24 + 4),
                   *(undefined4 *)(local_24 + 8),0,0);
      }
    }
    if ((*(int *)(this + 0x70) == 0) ||
       (piVar4 = *(int **)(*(int *)(this + 0x70) + 8), piVar4 == (int *)0x0)) {
      (*(code *)PTR_createExtra_00548c98)(this);
    }
    else {
      (**(code **)(*piVar4 + 4))();
    }
    iVar5 = *(int *)(this + 0x70);
    uVar3 = (*(code *)PTR_operator_new_00549ef4)(0x10);
    (*(code *)PTR_QPixmap_00551078)(uVar3,auStack_30);
    puVar2 = PTR__QPixmap_00551cf4;
    *(undefined4 *)(iVar5 + 8) = uVar3;
    (*(code *)puVar2)(auStack_30);
LAB_001ea128:
    if (*(int *)(puVar1 + 0x3c68) != 0) goto LAB_001ea158;
  }
  (**(code **)(*(int *)this + 0x15c))(this,auStack_40);
LAB_001ea158:
  (*(code *)PTR__QPixmap_00551cf4)(auStack_40);
  return;
}


/* ==== QWidget::erase @ 001ea284 ==== */

/* QWidget::erase(QRegion const&) */

void __thiscall QWidget::erase(QWidget *this,QRegion *param_1)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined1 auStack_138 [4];
  int local_134;
  int local_130;
  undefined1 auStack_128 [264];
  
  iVar2 = (*(code *)PTR_backgroundMode_0054a60c)();
  puVar1 = PTR_QPainter_0054fedc;
  if ((iVar2 != 2) && ((*(uint *)(this + 0x38) & 4) != 0)) {
    uVar6 = *(uint *)(this + 0x3c);
    *(uint *)(this + 0x3c) = uVar6 & 0xfffbffff;
    (*(code *)puVar1)(auStack_128,this + 0x24);
    (*(code *)PTR_setClipRegion_00549dd4)(auStack_128,param_1);
    if ((*(int *)(this + 0x70) == 0) || (iVar2 = *(int *)(*(int *)(this + 0x70) + 8), iVar2 == 0)) {
      iVar3 = *(int *)(this + 0x50);
      iVar4 = *(int *)(this + 0x58);
      iVar5 = *(int *)(this + 0x54);
      iVar2 = *(int *)(this + 0x4c);
      (*(code *)PTR_QBrush_0054df84)(auStack_138,this + 0x5c,1);
      (*(code *)PTR_fillRect_0054ea68)
                (auStack_128,0,0,(iVar5 - iVar2) + 1,(iVar4 - iVar3) + 1,auStack_138);
      (*(code *)PTR__QBrush_0054b078)(auStack_138);
    }
    else {
      iVar2 = *(int *)(iVar2 + 0xc);
      if ((iVar2 != 0) && (*(int *)(iVar2 + 4) != 0)) {
        (*(code *)PTR_qt_backgroundOffset_0054eb4c)(&local_134,this);
        iVar3 = *(int *)(*(int *)(*(int *)(this + 0x70) + 8) + 0xc);
        iVar2 = *(int *)(iVar3 + 4);
        if (iVar2 == 0) {
          trap(0x1c00);
        }
        iVar3 = *(int *)(iVar3 + 8);
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        (*(code *)PTR_drawTiledPixmap_00549b74)
                  (auStack_128,0,0,(*(int *)(this + 0x54) - *(int *)(this + 0x4c)) + 1,
                   (*(int *)(this + 0x58) - *(int *)(this + 0x50)) + 1,
                   *(int *)(*(int *)(this + 0x70) + 8),local_134 % iVar2,local_130 % iVar3);
      }
    }
    if ((uVar6 & 0x40000) != 0) {
      (**(code **)(*(int *)this + 0x178))(this,0x40000);
    }
    (*(code *)PTR__QPainter_00551ed0)(auStack_128);
  }
  return;
}


/* ==== QWidget::erase @ 001ea504 ==== */

/* QWidget::erase(int, int, int, int) */

void __thiscall QWidget::erase(QWidget *this,int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined1 auStack_20 [8];
  
  iVar1 = (*(code *)PTR_backgroundMode_0054a60c)();
  if (iVar1 != 2) {
    (*(code *)PTR_QRegion_0054f2f4)(auStack_20,param_1,param_2,param_3,param_4,0);
    (*(code *)PTR_erase_0054fb5c)(this,auStack_20);
    (*(code *)PTR__QRegion_00551a34)(auStack_20);
  }
  return;
}


/* ==== QWidget::setIcon @ 001ecc48 ==== */

/* QWidget::setIcon(QPixmap const&) */

void __thiscall QWidget::setIcon(QWidget *this,QPixmap *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  int iVar4;
  undefined *local_38 [4];
  undefined *local_28 [4];
  
  if ((*(int *)(this + 0x70) == 0) || (iVar1 = *(int *)(*(int *)(this + 0x70) + 0x14), iVar1 == 0))
  {
    (*(code *)PTR_createTLExtra_0054bbd8)(this);
  }
  else {
    if (*(int **)(iVar1 + 8) != (int *)0x0) {
      (**(code **)(**(int **)(iVar1 + 8) + 4))();
      iVar1 = *(int *)(*(int *)(this + 0x70) + 0x14);
    }
    *(undefined4 *)(iVar1 + 8) = 0;
  }
  (*(code *)PTR_QBitmap_00549ec0)(local_28);
  if ((*(int *)(param_1 + 0xc) == 0) || (*(int *)(*(int *)(param_1 + 0xc) + 4) == 0)) {
    puVar3 = PTR_vtable_00550eb8;
  }
  else {
    iVar4 = *(int *)(*(int *)(this + 0x70) + 0x14);
    uVar2 = (*(code *)PTR_operator_new_00549ef4)(0x10);
    (*(code *)PTR_QPixmap_00551078)(uVar2,param_1);
    iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 0x14);
    *(undefined4 *)(iVar4 + 8) = uVar2;
    if (iVar1 == 0) {
      (*(code *)PTR_createHeuristicMask_0054ec6c)(local_38,param_1,1);
    }
    else {
      (*(code *)PTR_QBitmap_0054cb64)(local_38);
    }
    puVar3 = PTR_vtable_00550eb8;
    (*(code *)PTR_operator__0054f508)(local_28,local_38);
    local_38[0] = puVar3 + 8;
    (*(code *)PTR__QPixmap_00549c60)(local_38);
  }
  local_28[0] = puVar3 + 8;
  (*(code *)PTR__QPixmap_00549c60)(local_28);
  return;
}


/* ==== QWidget::hideWindow @ 001edf00 ==== */

/* QWidget::hideWindow() */

void __thiscall QWidget::hideWindow(QWidget *this)

{
  undefined *puVar1;
  QWidget *pQVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 auStack_38 [4];
  undefined1 auStack_34 [4];
  undefined1 auStack_30 [4];
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 auStack_24 [12];
  
  pQVar2 = (QWidget *)(*(code *)PTR_microFocusWidget_0054d1c8)();
  do {
    if (pQVar2 == (QWidget *)0x0) {
LAB_001edf70:
      (*(code *)PTR_deactivateWidgetCleanup_0054a2b4)(this);
      iVar3 = (*(code *)PTR_isEmpty_00548d38)(this + 0x74);
      puVar1 = PTR_PTR_0054867c;
      if (iVar3 == 0) {
        if ((*(uint *)(this + 0x3c) & 1) == 0) {
          pQVar2 = this + 0x4c;
          iVar3 = *(int *)(this + 0xc);
          (*(code *)PTR_QRegion_0054d5e8)(auStack_34,pQVar2,0);
          (*(code *)PTR_setChildrenAllocatedDirty_00549498)(iVar3,auStack_34,this);
          (*(code *)PTR__QRegion_00551a34)(auStack_34);
          *(undefined1 *)(iVar3 + 0x7c) = 1;
          if (*(int *)(iVar3 + 0x88) == 0) {
            uVar5 = *(uint *)(iVar3 + 0x38);
          }
          else {
            *(undefined4 *)(iVar3 + 0x88) = 0xffffffff;
            uVar5 = *(uint *)(iVar3 + 0x38);
          }
          if ((uVar5 & 4) != 0) {
            puVar6 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x24);
            puVar6[1] = 0xc;
            puVar1 = PTR_QRegion_0054d5e8;
            uVar8 = *(undefined4 *)(this + 0x58);
            uVar4 = *(undefined4 *)(this + 0x4c);
            uVar9 = *(undefined4 *)(this + 0x50);
            uVar7 = *(undefined4 *)(this + 0x54);
            *puVar6 = PTR_vtable_0054e41c + 8;
            puVar6[6] = uVar8;
            puVar6[3] = uVar4;
            puVar6[4] = uVar9;
            puVar6[5] = uVar7;
            *(undefined1 *)(puVar6 + 2) = 0;
            (*(code *)puVar1)(puVar6 + 7,pQVar2,0);
            puVar1 = PTR_postEvent_0054c154;
            *(undefined1 *)(puVar6 + 8) = 1;
            (*(code *)puVar1)(iVar3,puVar6);
            (*(code *)PTR_QRegion_0054d5e8)(auStack_38,pQVar2,0);
            (*(code *)(PTR_LAB_005486e4 + -0x304c))(iVar3,auStack_38,1);
            (*(code *)PTR__QRegion_00551a34)(auStack_38);
          }
        }
        else {
          if ((*(uint *)(this + 0x40) & 0x800) == 0) {
            PTR_PTR_0054867c[0x3c60] = 1;
          }
          (*(code *)PTR_releaseMouse_00548db8)(this);
          puVar1[0x3c60] = 0;
          uVar4 = (*(code *)PTR_qwsDisplay_0054d6bc)();
          uVar9 = *(undefined4 *)(this + 0x34);
          (*(code *)PTR_QRegion_005492f8)(auStack_30);
          (*(code *)PTR_requestRegion_00552034)(uVar4,uVar9,auStack_30);
          (*(code *)PTR__QRegion_00551a34)(auStack_30);
          uVar4 = (*(code *)PTR_qwsDisplay_0054d6bc)();
          (*(code *)PTR_requestFocus_0054f3b0)(uVar4,*(undefined4 *)(this + 0x34),0);
        }
        local_2c = 0;
        local_28 = 0;
        (*(code *)PTR_mapToGlobal_0054aec8)(auStack_24,this,&local_2c);
        (*(code *)PTR_updateRequestedRegion_0054ae30)(this,auStack_24);
      }
      return;
    }
    if (pQVar2 == this) {
      (*(code *)PTR_reset_00548c30)(0);
      goto LAB_001edf70;
    }
    pQVar2 = *(QWidget **)(pQVar2 + 0xc);
  } while( true );
}


/* ==== QWidget::reparent @ 001ee270 ==== */

/* QWidget::reparent(QWidget*, unsigned int, QPoint const&, bool) */

void __thiscall
QWidget::reparent(QWidget *this,QWidget *param_1,uint param_2,QPoint *param_3,bool param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  code *pcVar12;
  undefined1 auStack_58 [4];
  int *local_54;
  undefined *local_50;
  undefined4 local_4c;
  undefined1 local_48;
  undefined4 local_44;
  uint local_40;
  undefined4 local_3c;
  uint local_38;
  int **local_34;
  undefined1 *local_30;
  
  local_38 = (uint)param_4;
  local_3c = (*(code *)PTR_topLevelWidget_0054aa64)();
  local_30 = auStack_58;
  (*(code *)PTR_QCursor_0055120c)(local_30);
  local_40 = *(uint *)(this + 0x38) >> 4 & 1;
  if (local_40 != 0) {
    uVar2 = (*(code *)PTR_cursor_0054ae10)(this);
    (*(code *)PTR_operator__0054dbac)(local_30,uVar2);
    (**(code **)(*(int *)this + 0x6c))(this);
  }
  iVar4 = *(int *)(this + 0x34);
  if ((*(uint *)(this + 0x3c) & 8) != 0) {
    iVar4 = 0;
  }
  if ((((*(uint *)(this + 0x3c) & 1) == 0) && (*(int *)(this + 0xc) != 0)) &&
     ((*(uint *)(*(int *)(this + 0xc) + 0x38) & 1) != 0)) {
    (*(code *)PTR_hideWindow_0054c8bc)(this);
  }
  (*(code *)PTR_setWinId_0054e7ec)(this,0);
  piVar5 = *(int **)(this + 0xc);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 0x20))(piVar5,this);
    (*(code *)PTR_setChildrenAllocatedDirty_0054c0b4)(piVar5);
    *(undefined1 *)(piVar5 + 0x1f) = 1;
  }
  if (param_1 != (QWidget *)0x0) {
    pcVar12 = *(code **)(*(int *)param_1 + 0x1c);
    *(QWidget **)(this + 0xc) = param_1;
    (*pcVar12)(param_1,this);
    (*(code *)PTR_setChildrenAllocatedDirty_0054c0b4)(param_1);
    param_1[0x7c] = (QWidget)0x1;
  }
  local_34 = &local_54;
  uVar3 = *(uint *)(this + 0x40);
  iVar8 = *(int *)(this + 0x50);
  iVar10 = *(int *)(this + 0x54);
  iVar7 = *(int *)(this + 0x58);
  uVar11 = *(uint *)(this + 0x38);
  iVar9 = *(int *)(this + 0x4c);
  (*(code *)PTR_caption_0054bcc8)(local_34,this);
  *(uint *)(this + 0x38) = *(uint *)(this + 0x38) & 0xfffffff2;
  *(uint *)(this + 0x3c) = param_2;
  if ((((param_2 & 1) != 0) || (param_1 == (QWidget *)0x0)) ||
     (iVar1 = (*(code *)PTR_isVisibleTo_0055196c)(param_1,0), iVar1 != 0)) {
    (**(code **)(*(int *)this + 0x174))(this,8);
  }
  (**(code **)(*(int *)this + 0x16c))(this,0,1,1);
  (**(code **)(*(int *)this + 0xc4))
            (this,*(undefined4 *)param_3,*(undefined4 *)(param_3 + 4),(iVar10 - iVar9) + 1,
             (iVar7 - iVar8) + 1);
  (**(code **)(*(int *)this + 0x3c))(this,uVar11 >> 1 & 1 ^ 1);
  (**(code **)(*(int *)this + 0x90))(this,uVar3 >> 4 & 0xf);
  if ((local_54 == (int *)0x0) || (local_54[1] != 0)) {
    (*(code *)PTR_operator__0054cdd4)
              (*(undefined4 *)(*(int *)(this + 0x70) + 0x14),PTR_null_0054a4d0);
    (**(code **)(*(int *)this + 0x78))(this,local_34);
  }
  if (local_38 != 0) {
    (**(code **)(*(int *)this + 0x9c))(this);
  }
  if (0 < iVar4) {
    uVar2 = (*(code *)PTR_qwsDisplay_0054d6bc)();
    (*(code *)PTR_destroyRegion_0054c820)(uVar2,iVar4);
  }
  if (local_40 != 0) {
    (**(code **)(*(int *)this + 0x68))(this,local_30);
  }
  (*(code *)PTR_reparentFocusWidgets_00549c08)(this,local_3c);
  puVar6 = PTR_vtable_005501a8 + 8;
  local_4c = 0x15;
  local_48 = 0;
  local_44 = 0;
  local_50 = puVar6;
  (**(code **)(**(int **)PTR_qApp_0054b4d4 + 0x44))(*(int **)PTR_qApp_0054b4d4,this,&local_50);
  local_50 = puVar6;
  (*(code *)PTR__QEvent_0054cfe0)(&local_50);
  iVar4 = *local_54;
  *local_54 = iVar4 + -1;
  if (iVar4 + -1 == 0) {
    if (local_54 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR__QCursor_0055206c)(local_30);
  return;
}


/* ==== QWidget::raise @ 001f06cc ==== */

/* QWidget::raise() */

void __thiscall QWidget::raise(QWidget *this)

{
  bool bVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  QWidget *pQVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  QWidget *pQVar10;
  undefined1 auStack_58 [4];
  undefined1 auStack_54 [4];
  int *local_50;
  undefined1 auStack_4c [4];
  int *local_48;
  undefined *local_44 [9];
  
  iVar9 = *(int *)(this + 0xc);
  if (((iVar9 != 0) && (*(int *)(iVar9 + 0x10) != 0)) &&
     (iVar3 = (*(code *)PTR_findRef_0054c4f4)(*(int *)(iVar9 + 0x10),this,1), -1 < iVar3)) {
    uVar8 = *(undefined4 *)(iVar9 + 0x10);
    uVar4 = (*(code *)PTR_take_0054e43c)(uVar8);
    (*(code *)PTR_append_0054d92c)(uVar8,uVar4);
  }
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    if (iVar9 == 0) {
      return;
    }
    (*(code *)PTR_QRegion_0054d5e8)(auStack_58,this + 0x4c,0);
    (*(code *)PTR_setChildrenAllocatedDirty_00549498)(iVar9,auStack_58,this);
    (*(code *)PTR__QRegion_00551a34)(auStack_58);
    (*(code *)(PTR_LAB_005486e4 + -0x1364))(this,1);
    return;
  }
  if ((*(uint *)(this + 0x3c) & 0x800) == 0) {
    iVar9 = (*(code *)PTR_topData_00549d40)(this);
    uVar6 = *(uint *)(iVar9 + 0x1c);
    pQVar10 = this;
  }
  else {
    iVar9 = (*(code *)PTR_topData_00549d40)(this);
    uVar6 = *(uint *)(iVar9 + 0x1c);
    pQVar10 = (QWidget *)0x0;
  }
  if ((uVar6 & 2) == 0) {
    uVar6 = *(uint *)(this + 0x3c) >> 0xc & 1;
  }
  else {
    uVar6 = 2;
  }
  if (*(int *)(this + 0xc) != 0) {
    iVar9 = (*(code *)PTR_topLevelWidget_0054aa64)();
    iVar3 = (*(code *)PTR_topData_00549d40)(iVar9);
    if ((*(uint *)(iVar3 + 0x1c) & 2) == 0) {
      uVar7 = *(uint *)(iVar9 + 0x3c) >> 0xc & 1;
    }
    else {
      uVar7 = 2;
    }
    if (uVar6 < uVar7) {
      uVar6 = uVar7;
    }
  }
  uVar4 = (*(code *)PTR_qwsDisplay_0054d6bc)();
  (*(code *)PTR_setAltitude_0054fb88)(uVar4,*(undefined4 *)(this + 0x34),uVar6,1);
  bVar1 = true;
  if (*(int *)(this + 0x10) != 0) {
    (*(code *)PTR_QGListIterator_0054fc88)(auStack_54);
    puVar2 = PTR_vtable_0054dca8;
    (*(code *)PTR_QGList_00549770)(local_44);
    local_44[0] = puVar2 + 8;
    if (local_50 != (int *)0x0) {
      iVar9 = *local_50;
      while (iVar9 != 0) {
        if (((*(uint *)(iVar9 + 4) & 2) == 0) || ((*(uint *)(iVar9 + 0x3c) & 1) == 0)) {
          (*(code *)PTR_operator___0054d810)(auStack_54);
        }
        else {
          (*(code *)PTR_append_0054d92c)(local_44);
          (*(code *)PTR_operator___0054d810)(auStack_54);
        }
        if (local_50 == (int *)0x0) break;
        iVar9 = *local_50;
      }
    }
    (*(code *)PTR_QGListIterator_0054fc88)(auStack_4c,local_44);
    bVar1 = true;
    if ((local_48 != (int *)0x0) && (pQVar5 = (QWidget *)*local_48, pQVar5 != (QWidget *)0x0)) {
      do {
        if ((*(uint *)(pQVar5 + 0x38) & 4) == 0) {
          (*(code *)PTR_operator___0054d810)(auStack_4c);
        }
        else {
          (*(code *)PTR_raise_0054ced8)(pQVar5);
          (*(code *)PTR_operator___0054d810)(auStack_4c);
          bVar1 = false;
          pQVar10 = pQVar5;
        }
      } while ((local_48 != (int *)0x0) && (pQVar5 = (QWidget *)*local_48, pQVar5 != (QWidget *)0x0)
              );
    }
    (*(code *)PTR__QGListIterator_00548818)(auStack_4c);
    local_44[0] = puVar2 + 8;
    (*(code *)PTR_clear_00549828)(local_44);
    local_44[0] = PTR_vtable_0054a918 + 8;
    (*(code *)PTR_clear_00549828)(local_44);
    (*(code *)PTR__QGList_0054f600)(local_44);
    (*(code *)PTR__QGListIterator_00548818)(auStack_54);
  }
  if (((pQVar10 != (QWidget *)0x0) && (bVar1)) && ((*(uint *)(pQVar10 + 0x3c) & 1) != 0)) {
    (**(code **)(*(int *)pQVar10 + 0x8c))(pQVar10);
  }
  return;
}


/* ==== QWSInputMethod::reset @ 0020076c ==== */

/* QWSInputMethod::reset() */

void QWSInputMethod::reset(void)

{
  return;
}


/* ==== QWSInputMethod::setMicroFocus @ 00200774 ==== */

/* QWSInputMethod::setMicroFocus(int, int) */

void QWSInputMethod::setMicroFocus(int param_1,int param_2)

{
  return;
}


/* ==== QWSInputMethod::mouseHandler @ 0020077c ==== */

/* QWSInputMethod::mouseHandler(int, int) */

void QWSInputMethod::mouseHandler(int param_1,int param_2)

{
  return;
}


/* ==== QWSInputMethod::inputRect @ 00200784 ==== */

/* QWSInputMethod::inputRect() const */

void __thiscall QWSInputMethod::inputRect(QWSInputMethod *this)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = *(undefined4 *)(PTR_PTR_0054867c + 0x3dd0);
  uVar2 = *(undefined4 *)(PTR_PTR_0054867c + 0x3dc8);
  uVar1 = *(undefined4 *)(PTR_PTR_0054867c + 0x3dcc);
  *(undefined4 *)this = *(undefined4 *)(PTR_PTR_0054867c + 0x3dc4);
  *(undefined4 *)(this + 4) = uVar2;
  *(undefined4 *)(this + 8) = uVar1;
  *(undefined4 *)(this + 0xc) = uVar3;
  return;
}


/* ==== QWSInputMethod::QWSInputMethod @ 00200a8c ==== */

/* QWSInputMethod::QWSInputMethod() */

void __thiscall QWSInputMethod::QWSInputMethod(QWSInputMethod *this)

{
  (*(code *)PTR_QObject_0054e910)(this,0,0);
  *(undefined **)this = PTR_vtable_00551880 + 8;
  return;
}


/* ==== QWSInputMethod::QWSInputMethod @ 00200ae4 ==== */

/* QWSInputMethod::QWSInputMethod() */

void __thiscall QWSInputMethod::QWSInputMethod(QWSInputMethod *this)

{
  (*(code *)PTR_QObject_0054e910)(this,0,0);
  *(undefined **)this = PTR_vtable_00551880 + 8;
  return;
}


/* ==== QWSInputMethod::font @ 00200bec ==== */

/* QWSInputMethod::font() const */

QWSInputMethod * __thiscall QWSInputMethod::font(QWSInputMethod *this)

{
  if (*(int *)(PTR_PTR_0054867c + 0x3dd8) == 0) {
    (*(code *)PTR_font_0054eab8)(this,0);
    return this;
  }
  (*(code *)PTR_QFont_0054a37c)(this,*(int *)(PTR_PTR_0054867c + 0x3dd8));
  return this;
}


/* ==== QWSInputMethod::~QWSInputMethod @ 00200c6c ==== */

/* QWSInputMethod::~QWSInputMethod() */

void __thiscall QWSInputMethod::~QWSInputMethod(QWSInputMethod *this)

{
  undefined *puVar1;
  
  *(undefined **)this = PTR_vtable_00551880 + 8;
  (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1590);
  puVar1 = PTR__QObject_005504fc;
  if (this == *(QWSInputMethod **)(PTR_PTR_0054867c + 0x3ddc)) {
    *(undefined4 *)(PTR_PTR_0054867c + 0x3ddc) = 0;
    (*(code *)puVar1)(this);
                    /* WARNING: Could not recover jumptable at 0x00200d0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_operator_delete_0054f0c8)(this);
    return;
  }
  (*(code *)PTR__QObject_005504fc)();
                    /* WARNING: Could not recover jumptable at 0x00200ce8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSInputMethod::~QWSInputMethod @ 00200d14 ==== */

/* QWSInputMethod::~QWSInputMethod() */

void __thiscall QWSInputMethod::~QWSInputMethod(QWSInputMethod *this)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  *(undefined **)this = PTR_vtable_00551880 + 8;
  (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1590);
  UNRECOVERED_JUMPTABLE = PTR__QObject_005504fc;
  if (this == *(QWSInputMethod **)(PTR_PTR_0054867c + 0x3ddc)) {
    *(undefined4 *)(PTR_PTR_0054867c + 0x3ddc) = 0;
                    /* WARNING: Could not recover jumptable at 0x00200d90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)UNRECOVERED_JUMPTABLE)(this);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00200d7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QObject_005504fc)();
  return;
}


/* ==== QWSInputMethod::~QWSInputMethod @ 00200d98 ==== */

/* QWSInputMethod::~QWSInputMethod() */

void __thiscall QWSInputMethod::~QWSInputMethod(QWSInputMethod *this)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  *(undefined **)this = PTR_vtable_00551880 + 8;
  (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1590);
  UNRECOVERED_JUMPTABLE = PTR__QObject_005504fc;
  if (this == *(QWSInputMethod **)(PTR_PTR_0054867c + 0x3ddc)) {
    *(undefined4 *)(PTR_PTR_0054867c + 0x3ddc) = 0;
                    /* WARNING: Could not recover jumptable at 0x00200e14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)UNRECOVERED_JUMPTABLE)(this);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00200e00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QObject_005504fc)();
  return;
}


/* ==== QWSServer::~QWSServer @ 0020664c ==== */

/* QWSServer::~QWSServer() */

void __thiscall QWSServer::~QWSServer(QWSServer *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  uint *puVar12;
  int iVar13;
  int *piVar14;
  QWSServer *pQVar15;
  QWSServer *pQVar16;
  undefined *puVar17;
  
  uVar7 = **(uint **)(this + 0x34);
  *(undefined **)this = PTR_vtable_00549d90 + 8;
  puVar17 = PTR_operator_new_00549ef4;
  pQVar16 = this + 0x34;
  if (1 < uVar7) {
    **(uint **)(this + 0x34) = uVar7 - 1;
    puVar3 = (undefined4 *)(*(code *)puVar17)(0xc);
    puVar17 = PTR_operator_new_00549ef4;
    iVar13 = *(int *)(this + 0x34);
    uVar6 = *(undefined4 *)(iVar13 + 4);
    *puVar3 = 1;
    puVar3[1] = uVar6;
    iVar4 = (*(code *)puVar17)(0x18);
    puVar3[2] = iVar4;
    iVar13 = *(int *)(iVar13 + 8);
    *(undefined4 *)(iVar4 + 0xc) = 0;
    piVar14 = *(int **)(iVar13 + 8);
    if (piVar14 == (int *)0x0) {
      *(int *)iVar4 = iVar4;
      *(undefined4 *)(iVar4 + 8) = 0;
      *(int *)(iVar4 + 4) = iVar4;
      *(undefined4 **)pQVar16 = puVar3;
    }
    else {
      piVar5 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
      iVar13 = piVar14[4];
      iVar8 = piVar14[3];
      iVar11 = *piVar14;
      piVar5[5] = piVar14[5];
      piVar5[4] = iVar13;
      piVar5[3] = iVar8;
      if (iVar11 == 0) {
        *piVar5 = 0;
      }
      else {
        iVar13 = (*(code *)PTR_copy_00550c50)(puVar3);
        *(int **)(iVar13 + 8) = piVar5;
        *piVar5 = iVar13;
      }
      if (piVar14[1] == 0) {
        piVar5[1] = 0;
      }
      else {
        iVar13 = (*(code *)PTR_copy_00550c50)(puVar3);
        *(int **)(iVar13 + 8) = piVar5;
        piVar5[1] = iVar13;
      }
      piVar9 = (int *)puVar3[2];
      *(int **)(iVar4 + 8) = piVar5;
      *(int **)(piVar9[2] + 8) = piVar9;
      for (piVar14 = (int *)piVar9[2]; (int *)*piVar14 != (int *)0x0; piVar14 = (int *)*piVar14) {
      }
      *piVar9 = (int)piVar14;
      for (piVar14 = (int *)piVar9[2]; (int *)piVar14[1] != (int *)0x0; piVar14 = (int *)piVar14[1])
      {
      }
      piVar9[1] = (int)piVar14;
      *(undefined4 **)pQVar16 = puVar3;
    }
  }
  puVar12 = *(uint **)pQVar16;
  piVar14 = *(int **)puVar12[2];
  do {
    while( true ) {
      puVar17 = PTR_operator_new_00549ef4;
      if (1 < *puVar12) {
        *puVar12 = *puVar12 - 1;
        puVar12 = (uint *)(*(code *)puVar17)(0xc);
        puVar17 = PTR_operator_new_00549ef4;
        iVar4 = *(int *)pQVar16;
        uVar7 = *(uint *)(iVar4 + 4);
        *puVar12 = 1;
        puVar12[1] = uVar7;
        uVar7 = (*(code *)puVar17)(0x18);
        puVar12[2] = uVar7;
        iVar4 = *(int *)(iVar4 + 8);
        *(undefined4 *)(uVar7 + 0xc) = 0;
        piVar5 = *(int **)(iVar4 + 8);
        if (piVar5 == (int *)0x0) {
          *(uint *)uVar7 = uVar7;
          *(undefined4 *)(uVar7 + 8) = 0;
          *(uint *)(uVar7 + 4) = uVar7;
        }
        else {
          piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
          iVar4 = piVar5[4];
          iVar13 = piVar5[3];
          iVar8 = *piVar5;
          piVar9[5] = piVar5[5];
          piVar9[4] = iVar4;
          piVar9[3] = iVar13;
          if (iVar8 == 0) {
            *piVar9 = 0;
          }
          else {
            iVar4 = (*(code *)PTR_copy_00550c50)(puVar12);
            *(int **)(iVar4 + 8) = piVar9;
            *piVar9 = iVar4;
          }
          if (piVar5[1] == 0) {
            piVar9[1] = 0;
          }
          else {
            iVar4 = (*(code *)PTR_copy_00550c50)(puVar12);
            *(int **)(iVar4 + 8) = piVar9;
            piVar9[1] = iVar4;
          }
          piVar10 = (int *)puVar12[2];
          *(int **)(uVar7 + 8) = piVar9;
          *(int **)(piVar10[2] + 8) = piVar10;
          for (piVar5 = (int *)piVar10[2]; (int *)*piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
          }
          *piVar10 = (int)piVar5;
          for (piVar5 = (int *)piVar10[2]; (int *)piVar5[1] != (int *)0x0; piVar5 = (int *)piVar5[1]
              ) {
          }
          piVar10[1] = (int)piVar5;
        }
        *(uint **)pQVar16 = puVar12;
      }
      puVar17 = PTR_clear_00549828;
      if (piVar14 == (int *)puVar12[2]) {
        pQVar15 = this + 0xf4;
        this[0xf8] = (QWSServer)0x1;
        puVar1 = PTR_bgColor_0054f8f4;
        (*(code *)puVar17)(pQVar15);
        (*(code *)PTR_operator_delete_0054f0c8)(*(undefined4 *)puVar1);
        puVar17 = PTR_closeDisplay_00549688;
        *(undefined4 *)puVar1 = 0;
        (*(code *)puVar17)(this);
        (*(code *)PTR_closeMouse_00551c10)(this);
        (*(code *)PTR_closeKeyboard_0054f428)(this);
        iVar4 = *(int *)(this + 0x54);
        if (iVar4 != 0) {
          if (*(int *)(iVar4 + 8) != 0) {
            (*(code *)PTR_operator_delete___0054be4c)();
          }
          if (*(int **)(iVar4 + 0x14) != (int *)0x0) {
            (**(code **)(**(int **)(iVar4 + 0x14) + 4))();
          }
          (*(code *)PTR_operator_delete_0054f0c8)(iVar4);
        }
        piVar14 = *(int **)(this + 0x118);
        iVar4 = *piVar14;
        *piVar14 = iVar4 + -1;
        if ((iVar4 + -1 == 0) && (piVar14 != (int *)0x0)) {
          iVar4 = piVar14[2];
          if (*(int **)(iVar4 + 8) != (int *)0x0) {
            puVar17 = PTR_vtable_0054b5b4 + 8;
            piVar5 = *(int **)(iVar4 + 8);
            do {
              (*(code *)PTR_clear_0054be40)(piVar14,piVar5[1]);
              puVar2 = PTR_shared_null_0054e894;
              puVar1 = PTR_deleteSelf_0054db6c;
              piVar9 = (int *)piVar5[0xc];
              iVar4 = *piVar9;
              *piVar9 = iVar4 + -1;
              piVar10 = (int *)*piVar5;
              if (iVar4 + -1 == 0) {
                if (piVar9 == *(int **)puVar2) {
                  *(undefined4 *)puVar2 = 0;
                }
                (*(code *)puVar1)(piVar9);
              }
              puVar1 = PTR_clear_00549828;
              piVar5[4] = (int)puVar17;
              (*(code *)puVar1)(piVar5 + 4);
              (*(code *)PTR__QGList_0054f600)(piVar5 + 4);
              (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
              piVar5 = piVar10;
            } while (piVar10 != (int *)0x0);
            iVar4 = piVar14[2];
          }
          *(undefined4 *)(iVar4 + 0xc) = 0;
          *(undefined4 *)(iVar4 + 8) = 0;
          *(int *)(iVar4 + 4) = iVar4;
          *(int *)iVar4 = iVar4;
          piVar14[1] = 0;
          if (iVar4 != 0) {
            piVar5 = *(int **)(iVar4 + 0x30);
            iVar13 = *piVar5;
            *piVar5 = iVar13 + -1;
            if (iVar13 + -1 == 0) {
              if (piVar5 == *(int **)PTR_shared_null_0054e894) {
                *(undefined4 *)PTR_shared_null_0054e894 = 0;
              }
              (*(code *)PTR_deleteSelf_0054db6c)();
            }
            puVar17 = PTR_clear_00549828;
            *(undefined **)(iVar4 + 0x10) = PTR_vtable_0054b5b4 + 8;
            (*(code *)puVar17)(iVar4 + 0x10);
            (*(code *)PTR__QGList_0054f600)(iVar4 + 0x10);
            (*(code *)PTR_operator_delete_0054f0c8)(iVar4);
          }
          (*(code *)PTR_operator_delete_0054f0c8)(piVar14);
        }
        puVar17 = PTR_clear_00549828;
        *(undefined **)pQVar15 = PTR_vtable_00548ac4 + 8;
        (*(code *)puVar17)(pQVar15);
        (*(code *)PTR__QGList_0054f600)(pQVar15);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0xd0) = PTR_vtable_00548b84 + 8;
        (*(code *)puVar17)(this + 0xd0);
        (*(code *)PTR__QGList_0054f600)(this + 0xd0);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0xb0) = PTR_vtable_0054a07c + 8;
        (*(code *)puVar17)(this + 0xb0);
        (*(code *)PTR__QGList_0054f600)(this + 0xb0);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0x90) = PTR_vtable_00550454 + 8;
        (*(code *)puVar17)(this + 0x90);
        (*(code *)PTR__QGList_0054f600)(this + 0x90);
        (*(code *)PTR__QRegion_00551a34)(this + 0x88);
        (*(code *)PTR__QRegion_00551a34)(this + 0x84);
        (*(code *)PTR__QRegion_00551a34)(this + 0x80);
        (*(code *)PTR__QWSPropertyManager_0054a778)(this + 0x38);
        piVar14 = *(int **)pQVar16;
        iVar4 = *piVar14;
        *piVar14 = iVar4 + -1;
        if ((iVar4 + -1 == 0) && (piVar14 != (int *)0x0)) {
          iVar4 = piVar14[2];
          piVar5 = *(int **)(iVar4 + 8);
          if (*(int **)(iVar4 + 8) != (int *)0x0) {
            do {
              (*(code *)PTR_clear_005517bc)(piVar14,piVar5[1]);
              piVar9 = (int *)*piVar5;
              (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
              piVar5 = piVar9;
            } while (piVar9 != (int *)0x0);
            iVar4 = piVar14[2];
          }
          puVar17 = PTR_operator_delete_0054f0c8;
          *(undefined4 *)(iVar4 + 0xc) = 0;
          *(undefined4 *)(iVar4 + 8) = 0;
          *(int *)(iVar4 + 4) = iVar4;
          *(int *)iVar4 = iVar4;
          piVar14[1] = 0;
          (*(code *)puVar17)();
          (*(code *)PTR_operator_delete_0054f0c8)(piVar14);
        }
                    /* WARNING: Could not recover jumptable at 0x00206ec4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)PTR__QWSServerSocket_0054a1c4)(this);
        return;
      }
      if ((int *)piVar14[4] != (int *)0x0) {
        (**(code **)(*(int *)piVar14[4] + 4))();
        puVar12 = *(uint **)pQVar16;
      }
      piVar5 = (int *)piVar14[1];
      if ((int *)piVar14[1] == (int *)0x0) break;
      for (; (int *)*piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
      }
LAB_002069b4:
      piVar14 = piVar5;
    }
    piVar5 = (int *)piVar14[2];
    if (piVar14 == (int *)piVar5[1]) {
      while( true ) {
        piVar14 = piVar5;
        piVar5 = (int *)piVar14[2];
        if ((int *)piVar5[1] != piVar14) break;
      }
      if ((int *)piVar14[1] == piVar5) goto LAB_00206a1c;
      goto LAB_002069b4;
    }
    if ((int *)piVar14[1] != piVar5) goto LAB_002069b4;
LAB_00206a1c:
  } while( true );
}


/* ==== QWSServer::~QWSServer @ 00208074 ==== */

/* QWSServer::~QWSServer() */

void __thiscall QWSServer::~QWSServer(QWSServer *this)

{
  undefined *puVar1;
  undefined *puVar2;
  QWSServer *pQVar3;
  undefined4 *puVar4;
  int iVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int *piVar9;
  int *piVar10;
  undefined4 uVar11;
  uint uVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  uint *puVar16;
  int iVar17;
  int *piVar18;
  undefined4 *puVar19;
  QWSServer *pQVar20;
  undefined *puVar21;
  
  uVar12 = **(uint **)(this + 0x34);
  *(undefined **)this = PTR_vtable_00549d90 + 8;
  puVar21 = PTR_operator_new_00549ef4;
  pQVar3 = this + 0x34;
  if (1 < uVar12) {
    **(uint **)(this + 0x34) = uVar12 - 1;
    puVar4 = (undefined4 *)(*(code *)puVar21)(0xc);
    puVar21 = PTR_operator_new_00549ef4;
    iVar17 = *(int *)(this + 0x34);
    uVar11 = *(undefined4 *)(iVar17 + 4);
    *puVar4 = 1;
    puVar4[1] = uVar11;
    iVar5 = (*(code *)puVar21)(0x18);
    puVar4[2] = iVar5;
    iVar17 = *(int *)(iVar17 + 8);
    *(undefined4 *)(iVar5 + 0xc) = 0;
    piVar18 = *(int **)(iVar17 + 8);
    if (piVar18 == (int *)0x0) {
      *(int *)iVar5 = iVar5;
      *(undefined4 *)(iVar5 + 8) = 0;
      *(int *)(iVar5 + 4) = iVar5;
    }
    else {
      piVar6 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
      iVar17 = piVar18[4];
      iVar13 = piVar18[3];
      iVar15 = *piVar18;
      piVar6[5] = piVar18[5];
      piVar6[4] = iVar17;
      piVar6[3] = iVar13;
      if (iVar15 == 0) {
        *piVar6 = 0;
      }
      else {
        iVar17 = (*(code *)PTR_copy_00550c50)(puVar4);
        *(int **)(iVar17 + 8) = piVar6;
        *piVar6 = iVar17;
      }
      if (piVar18[1] == 0) {
        piVar6[1] = 0;
      }
      else {
        iVar17 = (*(code *)PTR_copy_00550c50)(puVar4);
        *(int **)(iVar17 + 8) = piVar6;
        piVar6[1] = iVar17;
      }
      *(int **)(iVar5 + 8) = piVar6;
      piVar6 = (int *)puVar4[2];
      *(int **)(piVar6[2] + 8) = piVar6;
      for (piVar18 = (int *)piVar6[2]; (int *)*piVar18 != (int *)0x0; piVar18 = (int *)*piVar18) {
      }
      *piVar6 = (int)piVar18;
      for (iVar5 = piVar6[2]; *(int *)(iVar5 + 4) != 0; iVar5 = *(int *)(iVar5 + 4)) {
      }
      piVar6[1] = iVar5;
    }
    *(undefined4 **)pQVar3 = puVar4;
  }
  puVar16 = *(uint **)pQVar3;
  piVar18 = *(int **)puVar16[2];
LAB_00208244:
  do {
    puVar21 = PTR_operator_new_00549ef4;
    if (1 < *puVar16) {
      *puVar16 = *puVar16 - 1;
      puVar16 = (uint *)(*(code *)puVar21)(0xc);
      puVar21 = PTR_operator_new_00549ef4;
      iVar5 = *(int *)pQVar3;
      uVar12 = *(uint *)(iVar5 + 4);
      *puVar16 = 1;
      puVar16[1] = uVar12;
      uVar12 = (*(code *)puVar21)(0x18);
      puVar16[2] = uVar12;
      iVar5 = *(int *)(iVar5 + 8);
      *(undefined4 *)(uVar12 + 0xc) = 0;
      puVar4 = *(undefined4 **)(iVar5 + 8);
      if (puVar4 == (undefined4 *)0x0) {
        *(uint *)uVar12 = uVar12;
        *(undefined4 *)(uVar12 + 8) = 0;
        *(uint *)(uVar12 + 4) = uVar12;
      }
      else {
        puVar7 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x18);
        uVar11 = puVar4[4];
        uVar14 = puVar4[3];
        puVar19 = (undefined4 *)*puVar4;
        puVar7[5] = puVar4[5];
        puVar7[4] = uVar11;
        puVar7[3] = uVar14;
        if (puVar19 == (undefined4 *)0x0) {
          puVar4 = (undefined4 *)puVar4[1];
          *puVar7 = 0;
          if (puVar4 == (undefined4 *)0x0) goto LAB_00208774;
LAB_00208458:
          puVar19 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x18);
          uVar11 = puVar4[4];
          uVar14 = puVar4[3];
          piVar6 = (int *)*puVar4;
          puVar19[5] = puVar4[5];
          puVar19[4] = uVar11;
          puVar19[3] = uVar14;
          if (piVar6 == (int *)0x0) {
            piVar6 = (int *)puVar4[1];
            *puVar19 = 0;
            if (piVar6 == (int *)0x0) goto LAB_00208c5c;
LAB_00208520:
            piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
            iVar5 = piVar6[4];
            iVar17 = piVar6[3];
            iVar13 = *piVar6;
            piVar9[5] = piVar6[5];
            piVar9[4] = iVar5;
            piVar9[3] = iVar17;
            if (iVar13 == 0) {
              *piVar9 = 0;
            }
            else {
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              *(int **)(iVar5 + 8) = piVar9;
              *piVar9 = iVar5;
            }
            piVar6 = (int *)piVar6[1];
            if (piVar6 == (int *)0x0) {
              piVar9[1] = 0;
              piVar9[2] = (int)puVar19;
              puVar19[1] = piVar9;
            }
            else {
              piVar10 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
              iVar5 = piVar6[4];
              iVar17 = piVar6[3];
              iVar13 = *piVar6;
              piVar10[5] = piVar6[5];
              piVar10[4] = iVar5;
              piVar10[3] = iVar17;
              if (iVar13 == 0) {
                *piVar10 = 0;
              }
              else {
                iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
                *(int **)(iVar5 + 8) = piVar10;
                *piVar10 = iVar5;
              }
              if (piVar6[1] == 0) {
                piVar10[1] = 0;
                piVar10[2] = (int)piVar9;
                piVar9[1] = (int)piVar10;
              }
              else {
                iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
                *(int **)(iVar5 + 8) = piVar10;
                piVar10[1] = iVar5;
                piVar10[2] = (int)piVar9;
                piVar9[1] = (int)piVar10;
              }
              piVar9[2] = (int)puVar19;
              puVar19[1] = piVar9;
            }
          }
          else {
            piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
            iVar5 = piVar6[4];
            iVar17 = piVar6[3];
            iVar13 = *piVar6;
            piVar9[5] = piVar6[5];
            piVar9[4] = iVar5;
            piVar9[3] = iVar17;
            if (iVar13 == 0) {
              iVar5 = piVar6[1];
              *piVar9 = 0;
              if (iVar5 == 0) goto LAB_00208c74;
LAB_002084ec:
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              *(int **)(iVar5 + 8) = piVar9;
              piVar9[1] = iVar5;
            }
            else {
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              iVar17 = piVar6[1];
              *(int **)(iVar5 + 8) = piVar9;
              *piVar9 = iVar5;
              if (iVar17 != 0) goto LAB_002084ec;
LAB_00208c74:
              piVar9[1] = 0;
            }
            piVar9[2] = (int)puVar19;
            *puVar19 = piVar9;
            piVar6 = (int *)puVar4[1];
            if (piVar6 != (int *)0x0) goto LAB_00208520;
LAB_00208c5c:
            puVar19[1] = 0;
          }
          puVar19[2] = puVar7;
          puVar7[1] = puVar19;
        }
        else {
          puVar8 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x18);
          uVar11 = puVar19[4];
          uVar14 = puVar19[3];
          piVar6 = (int *)*puVar19;
          puVar8[5] = puVar19[5];
          puVar8[4] = uVar11;
          puVar8[3] = uVar14;
          if (piVar6 == (int *)0x0) {
            *puVar8 = 0;
          }
          else {
            piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
            iVar5 = piVar6[4];
            iVar17 = piVar6[3];
            iVar13 = *piVar6;
            piVar9[5] = piVar6[5];
            piVar9[4] = iVar5;
            piVar9[3] = iVar17;
            if (iVar13 == 0) {
              *piVar9 = 0;
            }
            else {
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              *(int **)(iVar5 + 8) = piVar9;
              *piVar9 = iVar5;
            }
            if (piVar6[1] == 0) {
              piVar9[1] = 0;
            }
            else {
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              *(int **)(iVar5 + 8) = piVar9;
              piVar9[1] = iVar5;
            }
            piVar9[2] = (int)puVar8;
            *puVar8 = piVar9;
          }
          piVar6 = (int *)puVar19[1];
          if (piVar6 == (int *)0x0) {
            puVar8[1] = 0;
          }
          else {
            piVar9 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
            iVar5 = piVar6[4];
            iVar17 = piVar6[3];
            iVar13 = *piVar6;
            piVar9[5] = piVar6[5];
            piVar9[4] = iVar5;
            piVar9[3] = iVar17;
            if (iVar13 == 0) {
              iVar5 = piVar6[1];
              *piVar9 = 0;
            }
            else {
              iVar17 = (*(code *)PTR_copy_00550c50)(puVar16);
              iVar5 = piVar6[1];
              *(int **)(iVar17 + 8) = piVar9;
              *piVar9 = iVar17;
            }
            if (iVar5 == 0) {
              piVar9[1] = 0;
              piVar9[2] = (int)puVar8;
              puVar8[1] = piVar9;
            }
            else {
              iVar5 = (*(code *)PTR_copy_00550c50)(puVar16);
              *(int **)(iVar5 + 8) = piVar9;
              piVar9[1] = iVar5;
              piVar9[2] = (int)puVar8;
              puVar8[1] = piVar9;
            }
          }
          puVar8[2] = puVar7;
          *puVar7 = puVar8;
          puVar4 = (undefined4 *)puVar4[1];
          if (puVar4 != (undefined4 *)0x0) goto LAB_00208458;
LAB_00208774:
          puVar7[1] = 0;
        }
        *(undefined4 **)(uVar12 + 8) = puVar7;
        piVar9 = (int *)puVar16[2];
        *(int **)(piVar9[2] + 8) = piVar9;
        for (piVar6 = (int *)piVar9[2]; (int *)*piVar6 != (int *)0x0; piVar6 = (int *)*piVar6) {
        }
        *piVar9 = (int)piVar6;
        for (iVar5 = piVar9[2]; *(int *)(iVar5 + 4) != 0; iVar5 = *(int *)(iVar5 + 4)) {
        }
        piVar9[1] = iVar5;
      }
      *(uint **)pQVar3 = puVar16;
    }
    puVar21 = PTR_clear_00549828;
    if (piVar18 == (int *)puVar16[2]) {
      pQVar20 = this + 0xf4;
      this[0xf8] = (QWSServer)0x1;
      puVar1 = PTR_bgColor_0054f8f4;
      (*(code *)puVar21)(pQVar20);
      (*(code *)PTR_operator_delete_0054f0c8)(*(undefined4 *)puVar1);
      puVar21 = PTR_closeDisplay_00549688;
      *(undefined4 *)puVar1 = 0;
      (*(code *)puVar21)(this);
      (*(code *)PTR_closeMouse_00551c10)(this);
      (*(code *)PTR_closeKeyboard_0054f428)(this);
      iVar5 = *(int *)(this + 0x54);
      if (iVar5 != 0) {
        if (*(int *)(iVar5 + 8) != 0) {
          (*(code *)PTR_operator_delete___0054be4c)();
        }
        if (*(int **)(iVar5 + 0x14) != (int *)0x0) {
          (**(code **)(**(int **)(iVar5 + 0x14) + 4))();
        }
        (*(code *)PTR_operator_delete_0054f0c8)(iVar5);
      }
      piVar18 = *(int **)(this + 0x118);
      iVar5 = *piVar18;
      *piVar18 = iVar5 + -1;
      if ((iVar5 + -1 == 0) && (piVar18 != (int *)0x0)) {
        iVar5 = piVar18[2];
        if (*(int **)(iVar5 + 8) != (int *)0x0) {
          puVar21 = PTR_vtable_0054b5b4 + 8;
          piVar6 = *(int **)(iVar5 + 8);
          do {
            (*(code *)PTR_clear_0054be40)(piVar18,piVar6[1]);
            puVar2 = PTR_shared_null_0054e894;
            puVar1 = PTR_deleteSelf_0054db6c;
            piVar9 = (int *)piVar6[0xc];
            iVar5 = *piVar9;
            *piVar9 = iVar5 + -1;
            piVar10 = (int *)*piVar6;
            if (iVar5 + -1 == 0) {
              if (piVar9 == *(int **)puVar2) {
                *(undefined4 *)puVar2 = 0;
              }
              (*(code *)puVar1)(piVar9);
            }
            puVar1 = PTR_clear_00549828;
            piVar6[4] = (int)puVar21;
            (*(code *)puVar1)(piVar6 + 4);
            (*(code *)PTR__QGList_0054f600)(piVar6 + 4);
            (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
            piVar6 = piVar10;
          } while (piVar10 != (int *)0x0);
          iVar5 = piVar18[2];
        }
        *(undefined4 *)(iVar5 + 0xc) = 0;
        *(undefined4 *)(iVar5 + 8) = 0;
        *(int *)(iVar5 + 4) = iVar5;
        *(int *)iVar5 = iVar5;
        piVar18[1] = 0;
        if (iVar5 != 0) {
          piVar6 = *(int **)(iVar5 + 0x30);
          iVar17 = *piVar6;
          *piVar6 = iVar17 + -1;
          if (iVar17 + -1 == 0) {
            if (piVar6 == *(int **)PTR_shared_null_0054e894) {
              *(undefined4 *)PTR_shared_null_0054e894 = 0;
            }
            (*(code *)PTR_deleteSelf_0054db6c)();
          }
          puVar21 = PTR_clear_00549828;
          *(undefined **)(iVar5 + 0x10) = PTR_vtable_0054b5b4 + 8;
          (*(code *)puVar21)(iVar5 + 0x10);
          (*(code *)PTR__QGList_0054f600)(iVar5 + 0x10);
          (*(code *)PTR_operator_delete_0054f0c8)(iVar5);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar18);
      }
      puVar21 = PTR_clear_00549828;
      *(undefined **)pQVar20 = PTR_vtable_00548ac4 + 8;
      (*(code *)puVar21)(pQVar20);
      (*(code *)PTR__QGList_0054f600)(pQVar20);
      puVar21 = PTR_clear_00549828;
      *(undefined **)(this + 0xd0) = PTR_vtable_00548b84 + 8;
      (*(code *)puVar21)(this + 0xd0);
      (*(code *)PTR__QGList_0054f600)(this + 0xd0);
      puVar21 = PTR_clear_00549828;
      *(undefined **)(this + 0xb0) = PTR_vtable_0054a07c + 8;
      (*(code *)puVar21)(this + 0xb0);
      (*(code *)PTR__QGList_0054f600)(this + 0xb0);
      puVar21 = PTR_clear_00549828;
      *(undefined **)(this + 0x90) = PTR_vtable_00550454 + 8;
      (*(code *)puVar21)(this + 0x90);
      (*(code *)PTR__QGList_0054f600)(this + 0x90);
      (*(code *)PTR__QRegion_00551a34)(this + 0x88);
      (*(code *)PTR__QRegion_00551a34)(this + 0x84);
      (*(code *)PTR__QRegion_00551a34)(this + 0x80);
      (*(code *)PTR__QWSPropertyManager_0054a778)(this + 0x38);
      piVar18 = *(int **)pQVar3;
      iVar5 = *piVar18;
      *piVar18 = iVar5 + -1;
      if ((iVar5 + -1 == 0) && (piVar18 != (int *)0x0)) {
        iVar5 = piVar18[2];
        piVar6 = *(int **)(iVar5 + 8);
        if (*(int **)(iVar5 + 8) != (int *)0x0) {
          do {
            (*(code *)PTR_clear_005517bc)(piVar18,piVar6[1]);
            piVar9 = (int *)*piVar6;
            (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
            piVar6 = piVar9;
          } while (piVar9 != (int *)0x0);
          iVar5 = piVar18[2];
        }
        puVar21 = PTR_operator_delete_0054f0c8;
        *(undefined4 *)(iVar5 + 0xc) = 0;
        *(undefined4 *)(iVar5 + 8) = 0;
        *(int *)(iVar5 + 4) = iVar5;
        *(int *)iVar5 = iVar5;
        piVar18[1] = 0;
        (*(code *)puVar21)();
        (*(code *)PTR_operator_delete_0054f0c8)(piVar18);
      }
                    /* WARNING: Could not recover jumptable at 0x00208c34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR__QWSServerSocket_0054a1c4)(this);
      return;
    }
    if ((int *)piVar18[4] != (int *)0x0) {
      (**(code **)(*(int *)piVar18[4] + 4))();
      puVar16 = *(uint **)pQVar3;
    }
    piVar6 = (int *)piVar18[1];
    if ((int *)piVar18[1] == (int *)0x0) {
      piVar6 = (int *)piVar18[2];
      if (piVar18 == (int *)piVar6[1]) {
        while( true ) {
          piVar18 = piVar6;
          piVar6 = (int *)piVar18[2];
          if ((int *)piVar6[1] != piVar18) break;
        }
        if ((int *)piVar18[1] != piVar6) goto LAB_002086f4;
      }
      else if ((int *)piVar18[1] != piVar6) goto LAB_002086f4;
      goto LAB_00208244;
    }
    for (; (int *)*piVar6 != (int *)0x0; piVar6 = (int *)*piVar6) {
    }
LAB_002086f4:
    piVar18 = piVar6;
  } while( true );
}


/* ==== QWSServer::sendPropertyNotifyEvent @ 002092e4 ==== */

/* QWSServer::sendPropertyNotifyEvent(int, int) */

void __thiscall QWSServer::sendPropertyNotifyEvent(QWSServer *this,int param_1,int param_2)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  uint *puVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  QWSServer *pQVar14;
  
  puVar1 = PTR_operator_new_00549ef4;
  uVar5 = **(uint **)(this + 0x34);
  pQVar14 = this + 0x34;
  if (uVar5 < 2) goto LAB_00209470;
  **(uint **)(this + 0x34) = uVar5 - 1;
  puVar2 = (undefined4 *)(*(code *)puVar1)(0xc);
  puVar1 = PTR_operator_new_00549ef4;
  iVar12 = *(int *)(this + 0x34);
  uVar6 = *(undefined4 *)(iVar12 + 4);
  *puVar2 = 1;
  puVar2[1] = uVar6;
  iVar3 = (*(code *)puVar1)(0x18);
  puVar2[2] = iVar3;
  iVar12 = *(int *)(iVar12 + 8);
  *(undefined4 *)(iVar3 + 0xc) = 0;
  piVar13 = *(int **)(iVar12 + 8);
  if (piVar13 == (int *)0x0) {
    *(int *)iVar3 = iVar3;
    *(undefined4 *)(iVar3 + 8) = 0;
    *(int *)(iVar3 + 4) = iVar3;
    *(undefined4 **)pQVar14 = puVar2;
    goto LAB_00209470;
  }
  piVar4 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
  iVar12 = piVar13[4];
  iVar7 = piVar13[3];
  iVar11 = *piVar13;
  piVar4[5] = piVar13[5];
  piVar4[4] = iVar12;
  piVar4[3] = iVar7;
  if (iVar11 == 0) {
    iVar12 = piVar13[1];
    *piVar4 = 0;
    if (iVar12 == 0) goto LAB_002096f0;
LAB_002093f8:
    iVar12 = (*(code *)PTR_copy_00550c50)(puVar2);
    *(int **)(iVar12 + 8) = piVar4;
    piVar4[1] = iVar12;
  }
  else {
    iVar12 = (*(code *)PTR_copy_00550c50)(puVar2);
    iVar7 = piVar13[1];
    *(int **)(iVar12 + 8) = piVar4;
    *piVar4 = iVar12;
    if (iVar7 != 0) goto LAB_002093f8;
LAB_002096f0:
    piVar4[1] = 0;
  }
  piVar8 = (int *)puVar2[2];
  *(int **)(iVar3 + 8) = piVar4;
  *(int **)(piVar8[2] + 8) = piVar8;
  piVar13 = (int *)piVar8[2];
  while ((int *)*piVar13 != (int *)0x0) {
    piVar13 = (int *)*piVar13;
  }
  *piVar8 = (int)piVar13;
  piVar13 = (int *)piVar8[2];
  while ((int *)piVar13[1] != (int *)0x0) {
    piVar13 = (int *)piVar13[1];
  }
  piVar8[1] = (int)piVar13;
  *(undefined4 **)pQVar14 = puVar2;
LAB_00209470:
  puVar9 = *(uint **)pQVar14;
  piVar13 = *(int **)puVar9[2];
LAB_00209484:
  do {
    puVar1 = PTR_operator_new_00549ef4;
    if (1 < *puVar9) {
      *puVar9 = *puVar9 - 1;
      puVar9 = (uint *)(*(code *)puVar1)(0xc);
      puVar1 = PTR_operator_new_00549ef4;
      iVar3 = *(int *)pQVar14;
      uVar5 = *(uint *)(iVar3 + 4);
      *puVar9 = 1;
      puVar9[1] = uVar5;
      uVar5 = (*(code *)puVar1)(0x18);
      puVar9[2] = uVar5;
      iVar3 = *(int *)(iVar3 + 8);
      *(undefined4 *)(uVar5 + 0xc) = 0;
      piVar4 = *(int **)(iVar3 + 8);
      if (piVar4 == (int *)0x0) {
        *(uint *)uVar5 = uVar5;
        *(undefined4 *)(uVar5 + 8) = 0;
        *(uint *)(uVar5 + 4) = uVar5;
      }
      else {
        piVar8 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
        iVar3 = piVar4[4];
        iVar12 = piVar4[3];
        iVar7 = *piVar4;
        piVar8[5] = piVar4[5];
        piVar8[4] = iVar3;
        piVar8[3] = iVar12;
        if (iVar7 == 0) {
          *piVar8 = 0;
        }
        else {
          iVar3 = (*(code *)PTR_copy_00550c50)(puVar9);
          *(int **)(iVar3 + 8) = piVar8;
          *piVar8 = iVar3;
        }
        if (piVar4[1] == 0) {
          piVar8[1] = 0;
        }
        else {
          iVar3 = (*(code *)PTR_copy_00550c50)(puVar9);
          *(int **)(iVar3 + 8) = piVar8;
          piVar8[1] = iVar3;
        }
        piVar10 = (int *)puVar9[2];
        *(int **)(uVar5 + 8) = piVar8;
        *(int **)(piVar10[2] + 8) = piVar10;
        piVar4 = (int *)piVar10[2];
        while ((int *)*piVar4 != (int *)0x0) {
          piVar4 = (int *)*piVar4;
        }
        *piVar10 = (int)piVar4;
        piVar4 = (int *)piVar10[2];
        while ((int *)piVar4[1] != (int *)0x0) {
          piVar4 = (int *)piVar4[1];
        }
        piVar10[1] = (int)piVar4;
      }
      *(uint **)pQVar14 = puVar9;
    }
    if (piVar13 == (int *)puVar9[2]) {
      return;
    }
    (*(code *)PTR_sendPropertyNotifyEvent_00551f50)(piVar13[4],param_1,param_2);
    piVar4 = (int *)piVar13[1];
    if ((int *)piVar13[1] == (int *)0x0) {
      piVar4 = (int *)piVar13[2];
      if (piVar13 == (int *)piVar4[1]) {
        do {
          piVar13 = piVar4;
          piVar4 = (int *)piVar13[2];
        } while ((int *)piVar4[1] == piVar13);
      }
      if ((int *)piVar13[1] == piVar4) {
        puVar9 = *(uint **)pQVar14;
        goto LAB_00209484;
      }
    }
    else {
      while ((int *)*piVar4 != (int *)0x0) {
        piVar4 = (int *)*piVar4;
      }
    }
    puVar9 = *(uint **)pQVar14;
    piVar13 = piVar4;
  } while( true );
}


/* ==== QWSServer::sendMouseEventUnfiltered @ 0020e9e0 ==== */

/* QWSServer::sendMouseEventUnfiltered(QPoint const&, int) */

void QWSServer::sendMouseEventUnfiltered(QPoint *param_1,int param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 local_58;
  undefined *local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44;
  undefined4 *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  uint local_28;
  undefined4 local_24;
  
  puVar2 = PTR_mousePosition_00551364;
  puVar1 = PTR_qwsServer_00550120;
  uVar5 = *(undefined4 *)param_1;
  iVar7 = *(int *)PTR_qwsServer_00550120;
  *(undefined4 *)(PTR_mousePosition_00551364 + 4) = *(undefined4 *)(param_1 + 4);
  local_54 = PTR_vtable_0054f58c;
  local_40 = &local_34;
  iVar6 = *(int *)(iVar7 + 0x54);
  *(undefined4 *)puVar2 = uVar5;
  local_54 = local_54 + 8;
  puVar8 = *(undefined4 **)(iVar7 + 0x60);
  *(int *)(iVar6 + 0x1c) = param_2;
  local_50 = 2;
  local_4c = 0x14;
  local_48 = 0xffffffff;
  local_44 = 0;
  local_3c = 0;
  local_38 = 0;
  if ((puVar8 == (undefined4 *)0x0) &&
     (puVar8 = (undefined4 *)(*(code *)PTR_windowAt_0054a08c)(iVar7,param_1),
     puVar8 == (undefined4 *)0x0)) {
    local_34 = 0;
    (**(code **)(**(int **)PTR_qt_screencursor_0054929c + 0x10))
              (*(int **)PTR_qt_screencursor_0054929c,*(undefined4 *)param_1,
               *(undefined4 *)(param_1 + 4));
    iVar6 = *(int *)puVar1;
    if (*(int *)(iVar6 + 0x60) == 0) {
      uVar5 = (*(code *)PTR_systemCursor_0054ac08)(0);
      (*(code *)PTR_setCursor_0055186c)(iVar6,uVar5);
    }
    else {
      uVar5 = (*(code *)PTR_systemCursor_0054ac08)(0);
      *(undefined4 *)(iVar6 + 0x7c) = uVar5;
    }
  }
  else {
    local_34 = *puVar8;
    (**(code **)(**(int **)PTR_qt_screencursor_0054929c + 0x10))
              (*(int **)PTR_qt_screencursor_0054929c,*(undefined4 *)param_1,
               *(undefined4 *)(param_1 + 4));
  }
  if (((param_2 & 7U) != 0) && (*(char *)(*(int *)puVar1 + 100) == '\0')) {
    *(undefined4 **)(*(int *)puVar1 + 0x60) = puVar8;
  }
  local_30 = *(undefined4 *)param_1;
  local_2c = *(undefined4 *)(param_1 + 4);
  local_28 = param_2 | *(uint *)(PTR_PTR_0054867c + 0x3df8);
  local_24 = (*(code *)PTR_elapsed_0054a824)(*(int *)puVar1 + 0x50);
  local_58 = 0xffffffff;
  piVar3 = (int *)(*(code *)PTR_operator___0054a610)(*(int *)puVar1 + 0x34,&local_58);
  iVar6 = *piVar3;
  iVar7 = 0;
  if (puVar8 != (undefined4 *)0x0) {
    iVar7 = puVar8[5];
  }
  iVar4 = *(int *)(PTR_PTR_0054867c + 0x3dfc);
  *(int *)(PTR_PTR_0054867c + 0x3dfc) = param_2;
  if (((iVar4 < param_2) && (*(int *)(PTR_PTR_0054867c + 0x3ddc) != 0)) &&
     (*(int *)(PTR_PTR_0054867c + -0x7c8c) != -1)) {
    puVar9 = *(undefined4 **)(PTR_PTR_0054867c + 0x3de8);
    if (puVar9 == (undefined4 *)0x0) {
      puVar9 = *(undefined4 **)(*(int *)puVar1 + 0x5c);
    }
    if (iVar7 == iVar6) {
      iVar4 = (*(code *)PTR_widgetAt_00549798)
                        (*(undefined4 *)param_1,*(undefined4 *)(param_1 + 4),0);
    }
    else {
      iVar4 = 0;
    }
    if ((puVar9 != puVar8) &&
       (((iVar4 == 0 || ((*(uint *)(iVar4 + 0x3c) & 0x800) == 0)) ||
        ((*(uint *)(iVar4 + 0x40) >> 4 & 0xf) != 0)))) {
      (*(code *)PTR_resetInputMethod_0054bc88)();
    }
  }
  if (iVar6 != 0) {
    (*(code *)PTR_sendEvent_00551f80)(iVar6,&local_54);
  }
  if ((iVar7 != 0) && (iVar7 != iVar6)) {
    (*(code *)PTR_sendEvent_00551f80)(iVar7,&local_54);
  }
  iVar4 = *(int *)(*(int *)(*(int *)puVar1 + 0x54) + 0x18);
  if (((iVar4 != 0) && (iVar7 != iVar4)) && (iVar6 != iVar4)) {
    (*(code *)PTR_sendEvent_00551f80)(iVar4,&local_54);
  }
  iVar6 = *(int *)puVar1;
  *(int *)(*(int *)(iVar6 + 0x54) + 0x18) = iVar7;
  if (((param_2 & 7U) == 0) && (*(char *)(iVar6 + 100) == '\0')) {
    (*(code *)PTR_releaseMouse_0054cf30)(iVar6,*(undefined4 *)(iVar6 + 0x60));
  }
  local_54 = PTR_vtable_0054c048 + 8;
  (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_54);
  return;
}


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


/* ==== QWSServer::sendKeyEventUnfiltered @ 00211194 ==== */

/* QWSServer::sendKeyEventUnfiltered(int, int, int, bool, bool) */

void QWSServer::sendKeyEventUnfiltered
               (int param_1,int param_2,int param_3,bool param_4,bool param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  undefined *local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined1 local_48;
  undefined4 *local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined2 local_34;
  undefined2 local_32;
  int local_30;
  uint local_2c;
  
  local_54 = 4;
  local_44 = &local_38;
  local_58 = PTR_vtable_00551098 + 8;
  local_50 = 0x10;
  local_4c = 0xffffffff;
  local_48 = 0;
  local_40 = 0;
  local_3c = 0;
  (*(code *)PTR_memset_0054a00c)(local_44,0,0x10);
  puVar4 = *(undefined4 **)(PTR_PTR_0054867c + 0x3de8);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = *(undefined4 **)(*(int *)PTR_qwsServer_00550120 + 0x5c);
  }
  if (param_4) {
    local_38 = 0;
    if (puVar4 != (undefined4 *)0x0) {
      *(undefined4 **)(PTR_PTR_0054867c + 0x3df4) = puVar4;
LAB_00211268:
      local_38 = 0;
      if (puVar4 != (undefined4 *)0x0) goto LAB_00211270;
    }
  }
  else {
    if (*(undefined4 **)(PTR_PTR_0054867c + 0x3df4) == (undefined4 *)0x0) goto LAB_00211268;
    if (puVar4 != *(undefined4 **)(PTR_PTR_0054867c + 0x3df4)) {
      local_58 = PTR_vtable_0054c048 + 8;
      (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_58);
      return;
    }
LAB_00211270:
    local_38 = *puVar4;
  }
  if (param_1 < 0) {
    piVar13 = (int *)(*(code *)PTR_keyMap_0054cc7c)();
    iVar10 = *piVar13;
    while (local_34 = 0xffff, iVar10 != 0) {
      if (param_2 == iVar10) {
        local_34 = (undefined2)piVar13[1];
        break;
      }
      piVar13 = piVar13 + 3;
      iVar10 = *piVar13;
    }
  }
  else {
    local_34 = (undefined2)param_1;
  }
  puVar2 = PTR_qwsServer_00550120;
  puVar1 = PTR_operator_new_00549ef4;
  iVar10 = *(int *)PTR_qwsServer_00550120;
  local_2c = local_2c & 0xfffffffc | (uint)param_4 | (uint)param_5 << 1;
  uVar5 = **(uint **)(iVar10 + 0x34);
  local_32 = (undefined2)param_2;
  piVar13 = (int *)(iVar10 + 0x34);
  local_30 = param_3;
  if (uVar5 < 2) goto LAB_0021140c;
  **(uint **)(iVar10 + 0x34) = uVar5 - 1;
  puVar4 = (undefined4 *)(*(code *)puVar1)(0xc);
  puVar1 = PTR_operator_new_00549ef4;
  iVar11 = *(int *)(iVar10 + 0x34);
  uVar6 = *(undefined4 *)(iVar11 + 4);
  *puVar4 = 1;
  puVar4[1] = uVar6;
  iVar10 = (*(code *)puVar1)(0x18);
  puVar4[2] = iVar10;
  iVar11 = *(int *)(iVar11 + 8);
  *(undefined4 *)(iVar10 + 0xc) = 0;
  piVar12 = *(int **)(iVar11 + 8);
  if (piVar12 == (int *)0x0) {
    *(int *)iVar10 = iVar10;
    *(undefined4 *)(iVar10 + 8) = 0;
    *(int *)(iVar10 + 4) = iVar10;
    *piVar13 = (int)puVar4;
    goto LAB_0021140c;
  }
  piVar3 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
  iVar11 = piVar12[4];
  iVar7 = piVar12[3];
  iVar8 = *piVar12;
  piVar3[5] = piVar12[5];
  piVar3[4] = iVar11;
  piVar3[3] = iVar7;
  if (iVar8 == 0) {
    iVar11 = piVar12[1];
    *piVar3 = 0;
    if (iVar11 != 0) goto LAB_00211390;
LAB_00211708:
    piVar3[1] = 0;
  }
  else {
    iVar11 = (*(code *)PTR_copy_00550c50)(puVar4);
    iVar7 = piVar12[1];
    *(int **)(iVar11 + 8) = piVar3;
    *piVar3 = iVar11;
    if (iVar7 == 0) goto LAB_00211708;
LAB_00211390:
    iVar11 = (*(code *)PTR_copy_00550c50)(puVar4);
    *(int **)(iVar11 + 8) = piVar3;
    piVar3[1] = iVar11;
  }
  *(int **)(iVar10 + 8) = piVar3;
  piVar3 = (int *)puVar4[2];
  *(int **)(piVar3[2] + 8) = piVar3;
  piVar12 = (int *)piVar3[2];
  while ((int *)*piVar12 != (int *)0x0) {
    piVar12 = (int *)*piVar12;
  }
  *piVar3 = (int)piVar12;
  iVar10 = piVar3[2];
  while (*(int *)(iVar10 + 4) != 0) {
    iVar10 = *(int *)(iVar10 + 4);
  }
  piVar3[1] = iVar10;
  *piVar13 = (int)puVar4;
LAB_0021140c:
  piVar13 = (int *)**(undefined4 **)(*piVar13 + 8);
  do {
    while( true ) {
      puVar1 = PTR_operator_new_00549ef4;
      iVar10 = *(int *)puVar2;
      uVar5 = **(uint **)(iVar10 + 0x34);
      if (1 < uVar5) {
        **(uint **)(iVar10 + 0x34) = uVar5 - 1;
        puVar4 = (undefined4 *)(*(code *)puVar1)(0xc);
        puVar1 = PTR_operator_new_00549ef4;
        iVar7 = *(int *)(iVar10 + 0x34);
        uVar6 = *(undefined4 *)(iVar7 + 4);
        *puVar4 = 1;
        puVar4[1] = uVar6;
        iVar11 = (*(code *)puVar1)(0x18);
        puVar4[2] = iVar11;
        iVar7 = *(int *)(iVar7 + 8);
        *(undefined4 *)(iVar11 + 0xc) = 0;
        piVar12 = *(int **)(iVar7 + 8);
        if (piVar12 == (int *)0x0) {
          *(int *)iVar11 = iVar11;
          *(undefined4 *)(iVar11 + 8) = 0;
          *(int *)(iVar11 + 4) = iVar11;
        }
        else {
          piVar3 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
          iVar7 = piVar12[4];
          iVar8 = piVar12[3];
          iVar9 = *piVar12;
          piVar3[5] = piVar12[5];
          piVar3[4] = iVar7;
          piVar3[3] = iVar8;
          if (iVar9 == 0) {
            *piVar3 = 0;
          }
          else {
            iVar7 = (*(code *)PTR_copy_00550c50)(puVar4);
            *(int **)(iVar7 + 8) = piVar3;
            *piVar3 = iVar7;
          }
          if (piVar12[1] == 0) {
            piVar3[1] = 0;
          }
          else {
            iVar7 = (*(code *)PTR_copy_00550c50)(puVar4);
            *(int **)(iVar7 + 8) = piVar3;
            piVar3[1] = iVar7;
          }
          *(int **)(iVar11 + 8) = piVar3;
          piVar3 = (int *)puVar4[2];
          *(int **)(piVar3[2] + 8) = piVar3;
          piVar12 = (int *)piVar3[2];
          while ((int *)*piVar12 != (int *)0x0) {
            piVar12 = (int *)*piVar12;
          }
          *piVar3 = (int)piVar12;
          iVar11 = piVar3[2];
          while (*(int *)(iVar11 + 4) != 0) {
            iVar11 = *(int *)(iVar11 + 4);
          }
          piVar3[1] = iVar11;
        }
        *(int *)(iVar10 + 0x34) = (int)puVar4;
      }
      if (piVar13 == *(int **)(*(int *)(iVar10 + 0x34) + 8)) {
        local_58 = PTR_vtable_0054c048 + 8;
        (*(code *)PTR__QWSProtocolItem_0054d51c)(&local_58);
        return;
      }
      (*(code *)PTR_sendEvent_00551f80)(piVar13[4],&local_58);
      piVar12 = (int *)piVar13[1];
      if ((int *)piVar13[1] == (int *)0x0) break;
      while ((int *)*piVar12 != (int *)0x0) {
        piVar12 = (int *)*piVar12;
      }
LAB_002115d8:
      piVar13 = piVar12;
    }
    piVar12 = (int *)piVar13[2];
    if (piVar13 == (int *)piVar12[1]) {
      do {
        piVar13 = piVar12;
        piVar12 = (int *)piVar13[2];
      } while ((int *)piVar12[1] == piVar13);
    }
    if ((int *)piVar13[1] != piVar12) goto LAB_002115d8;
  } while( true );
}


/* ==== QWSServer::~QWSServer @ 00211af4 ==== */

/* QWSServer::~QWSServer() */

void __thiscall QWSServer::~QWSServer(QWSServer *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  int *piVar13;
  int *piVar14;
  QWSServer *pQVar15;
  QWSServer *pQVar16;
  undefined *puVar17;
  
  uVar8 = **(uint **)(this + 0x34);
  *(undefined **)this = PTR_vtable_00549d90 + 8;
  puVar17 = PTR_operator_new_00549ef4;
  pQVar16 = this + 0x34;
  if (1 < uVar8) {
    **(uint **)(this + 0x34) = uVar8 - 1;
    puVar3 = (undefined4 *)(*(code *)puVar17)(0xc);
    puVar17 = PTR_operator_new_00549ef4;
    iVar12 = *(int *)(this + 0x34);
    uVar7 = *(undefined4 *)(iVar12 + 4);
    *puVar3 = 1;
    puVar3[1] = uVar7;
    iVar4 = (*(code *)puVar17)(0x18);
    puVar3[2] = iVar4;
    iVar12 = *(int *)(iVar12 + 8);
    *(undefined4 *)(iVar4 + 0xc) = 0;
    piVar14 = *(int **)(iVar12 + 8);
    if (piVar14 == (int *)0x0) {
      *(int *)iVar4 = iVar4;
      *(undefined4 *)(iVar4 + 8) = 0;
      *(int *)(iVar4 + 4) = iVar4;
      *(undefined4 **)pQVar16 = puVar3;
    }
    else {
      piVar5 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
      iVar12 = piVar14[4];
      iVar9 = piVar14[3];
      iVar10 = *piVar14;
      piVar5[5] = piVar14[5];
      piVar5[4] = iVar12;
      piVar5[3] = iVar9;
      if (iVar10 == 0) {
        *piVar5 = 0;
      }
      else {
        iVar12 = (*(code *)PTR_copy_00550c50)(puVar3);
        *(int **)(iVar12 + 8) = piVar5;
        *piVar5 = iVar12;
      }
      if (piVar14[1] == 0) {
        piVar5[1] = 0;
      }
      else {
        iVar12 = (*(code *)PTR_copy_00550c50)(puVar3);
        *(int **)(iVar12 + 8) = piVar5;
        piVar5[1] = iVar12;
      }
      *(int **)(iVar4 + 8) = piVar5;
      piVar5 = (int *)puVar3[2];
      *(int **)(piVar5[2] + 8) = piVar5;
      for (piVar14 = (int *)piVar5[2]; (int *)*piVar14 != (int *)0x0; piVar14 = (int *)*piVar14) {
      }
      *piVar5 = (int)piVar14;
      for (iVar4 = piVar5[2]; *(int *)(iVar4 + 4) != 0; iVar4 = *(int *)(iVar4 + 4)) {
      }
      piVar5[1] = iVar4;
      *(undefined4 **)pQVar16 = puVar3;
    }
  }
  puVar11 = *(uint **)pQVar16;
  piVar14 = *(int **)puVar11[2];
  do {
    while( true ) {
      puVar17 = PTR_operator_new_00549ef4;
      if (1 < *puVar11) {
        *puVar11 = *puVar11 - 1;
        puVar11 = (uint *)(*(code *)puVar17)(0xc);
        puVar17 = PTR_operator_new_00549ef4;
        iVar4 = *(int *)pQVar16;
        uVar8 = *(uint *)(iVar4 + 4);
        *puVar11 = 1;
        puVar11[1] = uVar8;
        uVar8 = (*(code *)puVar17)(0x18);
        puVar11[2] = uVar8;
        iVar4 = *(int *)(iVar4 + 8);
        *(undefined4 *)(uVar8 + 0xc) = 0;
        piVar5 = *(int **)(iVar4 + 8);
        if (piVar5 == (int *)0x0) {
          *(uint *)uVar8 = uVar8;
          *(undefined4 *)(uVar8 + 8) = 0;
          *(uint *)(uVar8 + 4) = uVar8;
        }
        else {
          piVar6 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x18);
          iVar4 = piVar5[4];
          iVar12 = piVar5[3];
          iVar9 = *piVar5;
          piVar6[5] = piVar5[5];
          piVar6[4] = iVar4;
          piVar6[3] = iVar12;
          if (iVar9 == 0) {
            *piVar6 = 0;
          }
          else {
            iVar4 = (*(code *)PTR_copy_00550c50)(puVar11);
            *(int **)(iVar4 + 8) = piVar6;
            *piVar6 = iVar4;
          }
          if (piVar5[1] == 0) {
            piVar6[1] = 0;
          }
          else {
            iVar4 = (*(code *)PTR_copy_00550c50)(puVar11);
            *(int **)(iVar4 + 8) = piVar6;
            piVar6[1] = iVar4;
          }
          *(int **)(uVar8 + 8) = piVar6;
          piVar6 = (int *)puVar11[2];
          *(int **)(piVar6[2] + 8) = piVar6;
          for (piVar5 = (int *)piVar6[2]; (int *)*piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
          }
          *piVar6 = (int)piVar5;
          for (iVar4 = piVar6[2]; *(int *)(iVar4 + 4) != 0; iVar4 = *(int *)(iVar4 + 4)) {
          }
          piVar6[1] = iVar4;
        }
        *(uint **)pQVar16 = puVar11;
      }
      puVar17 = PTR_clear_00549828;
      if (piVar14 == (int *)puVar11[2]) {
        pQVar15 = this + 0xf4;
        this[0xf8] = (QWSServer)0x1;
        puVar1 = PTR_bgColor_0054f8f4;
        (*(code *)puVar17)(pQVar15);
        (*(code *)PTR_operator_delete_0054f0c8)(*(undefined4 *)puVar1);
        puVar17 = PTR_closeDisplay_00549688;
        *(undefined4 *)puVar1 = 0;
        (*(code *)puVar17)(this);
        (*(code *)PTR_closeMouse_00551c10)(this);
        (*(code *)PTR_closeKeyboard_0054f428)(this);
        iVar4 = *(int *)(this + 0x54);
        if (iVar4 != 0) {
          if (*(int *)(iVar4 + 8) != 0) {
            (*(code *)PTR_operator_delete___0054be4c)();
          }
          if (*(int **)(iVar4 + 0x14) != (int *)0x0) {
            (**(code **)(**(int **)(iVar4 + 0x14) + 4))();
          }
          (*(code *)PTR_operator_delete_0054f0c8)(iVar4);
        }
        piVar14 = *(int **)(this + 0x118);
        iVar4 = *piVar14;
        *piVar14 = iVar4 + -1;
        if ((iVar4 + -1 == 0) && (piVar14 != (int *)0x0)) {
          iVar4 = piVar14[2];
          if (*(int **)(iVar4 + 8) != (int *)0x0) {
            puVar17 = PTR_vtable_0054b5b4 + 8;
            piVar5 = *(int **)(iVar4 + 8);
            do {
              (*(code *)PTR_clear_0054be40)(piVar14,piVar5[1]);
              puVar2 = PTR_shared_null_0054e894;
              puVar1 = PTR_deleteSelf_0054db6c;
              piVar6 = (int *)piVar5[0xc];
              iVar4 = *piVar6;
              *piVar6 = iVar4 + -1;
              piVar13 = (int *)*piVar5;
              if (iVar4 + -1 == 0) {
                if (piVar6 == *(int **)puVar2) {
                  *(undefined4 *)puVar2 = 0;
                }
                (*(code *)puVar1)(piVar6);
              }
              puVar1 = PTR_clear_00549828;
              piVar5[4] = (int)puVar17;
              (*(code *)puVar1)(piVar5 + 4);
              (*(code *)PTR__QGList_0054f600)(piVar5 + 4);
              (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
              piVar5 = piVar13;
            } while (piVar13 != (int *)0x0);
            iVar4 = piVar14[2];
          }
          *(undefined4 *)(iVar4 + 0xc) = 0;
          *(undefined4 *)(iVar4 + 8) = 0;
          *(int *)(iVar4 + 4) = iVar4;
          *(int *)iVar4 = iVar4;
          piVar14[1] = 0;
          if (iVar4 != 0) {
            piVar5 = *(int **)(iVar4 + 0x30);
            iVar12 = *piVar5;
            *piVar5 = iVar12 + -1;
            if (iVar12 + -1 == 0) {
              if (piVar5 == *(int **)PTR_shared_null_0054e894) {
                *(undefined4 *)PTR_shared_null_0054e894 = 0;
              }
              (*(code *)PTR_deleteSelf_0054db6c)();
            }
            puVar17 = PTR_clear_00549828;
            *(undefined **)(iVar4 + 0x10) = PTR_vtable_0054b5b4 + 8;
            (*(code *)puVar17)(iVar4 + 0x10);
            (*(code *)PTR__QGList_0054f600)(iVar4 + 0x10);
            (*(code *)PTR_operator_delete_0054f0c8)(iVar4);
          }
          (*(code *)PTR_operator_delete_0054f0c8)(piVar14);
        }
        puVar17 = PTR_clear_00549828;
        *(undefined **)pQVar15 = PTR_vtable_00548ac4 + 8;
        (*(code *)puVar17)(pQVar15);
        (*(code *)PTR__QGList_0054f600)(pQVar15);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0xd0) = PTR_vtable_00548b84 + 8;
        (*(code *)puVar17)(this + 0xd0);
        (*(code *)PTR__QGList_0054f600)(this + 0xd0);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0xb0) = PTR_vtable_0054a07c + 8;
        (*(code *)puVar17)(this + 0xb0);
        (*(code *)PTR__QGList_0054f600)(this + 0xb0);
        puVar17 = PTR_clear_00549828;
        *(undefined **)(this + 0x90) = PTR_vtable_00550454 + 8;
        (*(code *)puVar17)(this + 0x90);
        (*(code *)PTR__QGList_0054f600)(this + 0x90);
        (*(code *)PTR__QRegion_00551a34)(this + 0x88);
        (*(code *)PTR__QRegion_00551a34)(this + 0x84);
        (*(code *)PTR__QRegion_00551a34)(this + 0x80);
        (*(code *)PTR__QWSPropertyManager_0054a778)(this + 0x38);
        piVar14 = *(int **)pQVar16;
        iVar4 = *piVar14;
        *piVar14 = iVar4 + -1;
        if ((iVar4 + -1 == 0) && (piVar14 != (int *)0x0)) {
          iVar4 = piVar14[2];
          piVar5 = *(int **)(iVar4 + 8);
          if (*(int **)(iVar4 + 8) != (int *)0x0) {
            do {
              (*(code *)PTR_clear_005517bc)(piVar14,piVar5[1]);
              piVar6 = (int *)*piVar5;
              (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
              piVar5 = piVar6;
            } while (piVar6 != (int *)0x0);
            iVar4 = piVar14[2];
          }
          puVar17 = PTR_operator_delete_0054f0c8;
          *(undefined4 *)(iVar4 + 0xc) = 0;
          *(undefined4 *)(iVar4 + 8) = 0;
          *(int *)(iVar4 + 4) = iVar4;
          *(int *)iVar4 = iVar4;
          piVar14[1] = 0;
          (*(code *)puVar17)();
          (*(code *)PTR_operator_delete_0054f0c8)(piVar14);
        }
        (*(code *)PTR__QWSServerSocket_0054a1c4)(this);
                    /* WARNING: Could not recover jumptable at 0x00212388. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)PTR_operator_delete_0054f0c8)(this);
        return;
      }
      if ((int *)piVar14[4] != (int *)0x0) {
        (**(code **)(*(int *)piVar14[4] + 4))();
        puVar11 = *(uint **)pQVar16;
      }
      piVar5 = (int *)piVar14[1];
      if ((int *)piVar14[1] == (int *)0x0) break;
      for (; (int *)*piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
      }
LAB_00211e64:
      piVar14 = piVar5;
    }
    piVar5 = (int *)piVar14[2];
    if (piVar14 == (int *)piVar5[1]) {
      while( true ) {
        piVar14 = piVar5;
        piVar5 = (int *)piVar14[2];
        if ((int *)piVar5[1] != piVar14) break;
      }
      if ((int *)piVar14[1] == piVar5) goto LAB_00211ecc;
      goto LAB_00211e64;
    }
    if ((int *)piVar14[1] != piVar5) goto LAB_00211e64;
LAB_00211ecc:
  } while( true );
}


/* ==== QWidget::hideEvent @ 002f7810 ==== */

/* QWidget::hideEvent(QHideEvent*) */

void QWidget::hideEvent(QHideEvent *param_1)

{
  return;
}


/* ==== QWidget::reparent @ 002f9b9c ==== */

/* QWidget::reparent(QWidget*, QPoint const&, bool) */

void __thiscall QWidget::reparent(QWidget *this,QWidget *param_1,QPoint *param_2,bool param_3)

{
  (**(code **)(*(int *)this + 0xe4))
            (this,param_1,*(uint *)(this + 0x3c) & 0xfffffff0,param_2,param_3);
  return;
}


/* ==== QWidget::QWidget @ 002fb188 ==== */

/* QWidget::QWidget(QWidget*, char const*, unsigned int) */

void __thiscall QWidget::QWidget(QWidget *this,QWidget *param_1,char *param_2,uint param_3)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [4];
  
  (*(code *)PTR_QObject_0054e910)();
  (*(code *)PTR_QPaintDevice_00550880)(this + 0x24,1);
  puVar1 = PTR_QPalette_0054e974;
  puVar4 = PTR_vtable_00548b70 + 0x1a0;
  *(undefined **)this = PTR_vtable_00548b70 + 8;
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x44) = 0;
  *(undefined **)(this + 0x24) = puVar4;
  *(undefined4 *)(this + 0x54) = 0xffffffff;
  *(undefined4 *)(this + 0x58) = 0xffffffff;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  *(undefined4 *)(this + 0x60) = 0x40000000;
  this[0x30] = (QWidget)0x0;
  *(undefined4 *)(this + 0x5c) = 0;
  (*(code *)puVar1)(this + 100);
  (*(code *)PTR_QFont_00551930)(this + 0x68);
  (*(code *)PTR_QRegion_005492f8)(this + 0x74);
  (*(code *)PTR_QRegion_005492f8)(this + 0x78);
  (*(code *)PTR_QRegion_005492f8)(this + 0x80);
  (*(code *)PTR_QRegion_005492f8)(this + 0x94);
  *(uint *)(this + 4) = *(uint *)(this + 4) | 2;
  *(uint *)(this + 0x40) = *(uint *)(this + 0x40) & 0xffff800f;
  puVar1 = PTR_operator__00549ed0;
  iVar7 = *(int *)(*(int *)(*(int *)(this + 100) + 4) + 0x28);
  *(uint *)(this + 0x3c) = param_3;
  *(undefined4 *)(this + 0x34) = 0;
  *(undefined4 *)(this + 0x38) = 0;
  *(undefined4 *)(this + 0x6c) = 0;
  *(undefined4 *)(this + 0x70) = 0;
  (*(code *)puVar1)(this + 0x5c,iVar7 + 8);
  (*(code *)PTR_create_0054fffc)(this,0,1,1);
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    (*(code *)PTR_QPalette_0054b50c)(auStack_24,*(int *)(this + 0xc) + 100);
  }
  else {
    (*(code *)PTR_palette_005518c4)(auStack_24,0);
  }
  (*(code *)PTR_operator__0054b6e4)(this + 100,auStack_24);
  (*(code *)PTR__QPalette_0054a944)(auStack_24);
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    (*(code *)PTR_QFont_0054a37c)(auStack_28,*(int *)(this + 0xc) + 0x68);
  }
  else {
    (*(code *)PTR_font_0054eab8)(auStack_28,0);
  }
  (*(code *)PTR_operator__0054b0ec)(this + 0x68,auStack_28);
  (*(code *)PTR__QFont_0054bc80)(auStack_28);
  if ((*(uint *)(this + 0x3c) & 8) == 0) {
    (*(code *)PTR_setBackgroundFromMode_005489c8)(this);
  }
  puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x1c);
  uVar5 = *(undefined4 *)(this + 0x48);
  puVar2[3] = *(undefined4 *)(this + 0x44);
  puVar2[4] = uVar5;
  puVar1 = PTR_postEvent_0054c154;
  uVar5 = *(undefined4 *)(this + 0x44);
  puVar4 = PTR_vtable_0054f7b8 + 8;
  puVar2[6] = *(undefined4 *)(this + 0x48);
  puVar2[1] = 0xd;
  *puVar2 = puVar4;
  puVar2[5] = uVar5;
  *(undefined1 *)(puVar2 + 2) = 0;
  (*(code *)puVar1)(this,puVar2);
  iVar3 = *(int *)(this + 0x50);
  iVar9 = *(int *)(this + 0x54);
  iVar7 = *(int *)(this + 0x4c);
  iVar8 = *(int *)(this + 0x58);
  puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x1c);
  puVar1 = PTR_postEvent_0054c154;
  iVar9 = (iVar9 - iVar7) + 1;
  iVar7 = (iVar8 - iVar3) + 1;
  puVar4 = PTR_vtable_00551948 + 8;
  puVar2[1] = 0xe;
  *puVar2 = puVar4;
  puVar2[6] = iVar7;
  puVar2[5] = iVar9;
  *(undefined1 *)(puVar2 + 2) = 0;
  puVar2[4] = iVar7;
  puVar2[3] = iVar9;
  (*(code *)puVar1)(this,puVar2);
  puVar1 = PTR_isVisibleTo_0055196c;
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    iVar7 = *(int *)(this + 0xc);
    if ((*(uint *)(iVar7 + 0x38) & 2) == 0) {
      iVar7 = (*(code *)PTR_isVisibleTo_0055196c)(iVar7,0);
    }
    else {
      *(uint *)(this + 0x38) = *(uint *)(this + 0x38) | 2;
      iVar7 = (*(code *)puVar1)(iVar7,0);
    }
    if (iVar7 != 0) {
      *(uint *)(this + 0x38) = *(uint *)(this + 0x38) | 8;
    }
  }
  else {
    uVar6 = *(uint *)(this + 0x38);
    *(uint *)(this + 0x38) = uVar6 | 8;
    if ((*(uint *)(this + 0x3c) & 2) != 0) {
      *(uint *)(this + 0x38) = uVar6 | 0x8008;
    }
    uVar5 = (*(code *)PTR_focusData_0054bd3c)(this,1);
    iVar7 = (*(code *)PTR_findRef_0054c4f4)(uVar5,this,1);
    if (iVar7 < 0) {
      (*(code *)PTR_append_0054d92c)(uVar5,this);
    }
  }
  return;
}


/* ==== QWidget::QWidget @ 002fb668 ==== */

/* QWidget::QWidget(QWidget*, char const*, unsigned int) */

void __thiscall QWidget::QWidget(QWidget *this,QWidget *param_1,char *param_2,uint param_3)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [4];
  
  (*(code *)PTR_QObject_0054e910)();
  (*(code *)PTR_QPaintDevice_00550880)(this + 0x24,1);
  puVar1 = PTR_QPalette_0054e974;
  puVar4 = PTR_vtable_00548b70 + 0x1a0;
  *(undefined **)this = PTR_vtable_00548b70 + 8;
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x44) = 0;
  *(undefined **)(this + 0x24) = puVar4;
  *(undefined4 *)(this + 0x54) = 0xffffffff;
  *(undefined4 *)(this + 0x58) = 0xffffffff;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  *(undefined4 *)(this + 0x60) = 0x40000000;
  this[0x30] = (QWidget)0x0;
  *(undefined4 *)(this + 0x5c) = 0;
  (*(code *)puVar1)(this + 100);
  (*(code *)PTR_QFont_00551930)(this + 0x68);
  (*(code *)PTR_QRegion_005492f8)(this + 0x74);
  (*(code *)PTR_QRegion_005492f8)(this + 0x78);
  (*(code *)PTR_QRegion_005492f8)(this + 0x80);
  (*(code *)PTR_QRegion_005492f8)(this + 0x94);
  *(uint *)(this + 4) = *(uint *)(this + 4) | 2;
  *(uint *)(this + 0x40) = *(uint *)(this + 0x40) & 0xffff800f;
  puVar1 = PTR_operator__00549ed0;
  iVar7 = *(int *)(*(int *)(*(int *)(this + 100) + 4) + 0x28);
  *(uint *)(this + 0x3c) = param_3;
  *(undefined4 *)(this + 0x34) = 0;
  *(undefined4 *)(this + 0x38) = 0;
  *(undefined4 *)(this + 0x6c) = 0;
  *(undefined4 *)(this + 0x70) = 0;
  (*(code *)puVar1)(this + 0x5c,iVar7 + 8);
  (*(code *)PTR_create_0054fffc)(this,0,1,1);
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    (*(code *)PTR_QPalette_0054b50c)(auStack_24,*(int *)(this + 0xc) + 100);
  }
  else {
    (*(code *)PTR_palette_005518c4)(auStack_24,0);
  }
  (*(code *)PTR_operator__0054b6e4)(this + 100,auStack_24);
  (*(code *)PTR__QPalette_0054a944)(auStack_24);
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    (*(code *)PTR_QFont_0054a37c)(auStack_28,*(int *)(this + 0xc) + 0x68);
  }
  else {
    (*(code *)PTR_font_0054eab8)(auStack_28,0);
  }
  (*(code *)PTR_operator__0054b0ec)(this + 0x68,auStack_28);
  (*(code *)PTR__QFont_0054bc80)(auStack_28);
  if ((*(uint *)(this + 0x3c) & 8) == 0) {
    (*(code *)PTR_setBackgroundFromMode_005489c8)(this);
  }
  puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x1c);
  uVar5 = *(undefined4 *)(this + 0x48);
  puVar2[3] = *(undefined4 *)(this + 0x44);
  puVar2[4] = uVar5;
  puVar1 = PTR_postEvent_0054c154;
  uVar5 = *(undefined4 *)(this + 0x44);
  puVar4 = PTR_vtable_0054f7b8 + 8;
  puVar2[6] = *(undefined4 *)(this + 0x48);
  puVar2[1] = 0xd;
  *puVar2 = puVar4;
  puVar2[5] = uVar5;
  *(undefined1 *)(puVar2 + 2) = 0;
  (*(code *)puVar1)(this,puVar2);
  iVar3 = *(int *)(this + 0x50);
  iVar9 = *(int *)(this + 0x54);
  iVar7 = *(int *)(this + 0x4c);
  iVar8 = *(int *)(this + 0x58);
  puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x1c);
  puVar1 = PTR_postEvent_0054c154;
  iVar9 = (iVar9 - iVar7) + 1;
  iVar7 = (iVar8 - iVar3) + 1;
  puVar4 = PTR_vtable_00551948 + 8;
  puVar2[1] = 0xe;
  *puVar2 = puVar4;
  puVar2[6] = iVar7;
  puVar2[5] = iVar9;
  *(undefined1 *)(puVar2 + 2) = 0;
  puVar2[4] = iVar7;
  puVar2[3] = iVar9;
  (*(code *)puVar1)(this,puVar2);
  puVar1 = PTR_isVisibleTo_0055196c;
  if ((*(uint *)(this + 0x3c) & 1) == 0) {
    iVar7 = *(int *)(this + 0xc);
    if ((*(uint *)(iVar7 + 0x38) & 2) == 0) {
      iVar7 = (*(code *)PTR_isVisibleTo_0055196c)(iVar7,0);
    }
    else {
      *(uint *)(this + 0x38) = *(uint *)(this + 0x38) | 2;
      iVar7 = (*(code *)puVar1)(iVar7,0);
    }
    if (iVar7 != 0) {
      *(uint *)(this + 0x38) = *(uint *)(this + 0x38) | 8;
    }
  }
  else {
    uVar6 = *(uint *)(this + 0x38);
    *(uint *)(this + 0x38) = uVar6 | 8;
    if ((*(uint *)(this + 0x3c) & 2) != 0) {
      *(uint *)(this + 0x38) = uVar6 | 0x8008;
    }
    uVar5 = (*(code *)PTR_focusData_0054bd3c)(this,1);
    iVar7 = (*(code *)PTR_findRef_0054c4f4)(uVar5,this,1);
    if (iVar7 < 0) {
      (*(code *)PTR_append_0054d92c)(uVar5,this);
    }
  }
  return;
}


/* ==== QWidget::event @ 002fbb90 ==== */

/* QWidget::event(QEvent*) */

undefined4 __thiscall QWidget::event(QWidget *this,QEvent *param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = (*(code *)PTR_event_0054bf78)();
  if (iVar1 != 0) {
    return 1;
  }
  uVar3 = *(uint *)(param_1 + 4);
  if (uVar3 < 0x4a) {
                    /* WARNING: Could not emulate address calculation at 0x002fbc24 */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*(code *)((int)&_gp_1 +
                      *(int *)(PTR_s_________ddhhhhd_b________004efff8_8_00548690 +
                              uVar3 * 4 + -0x51c4)))();
    return uVar2;
  }
  if ((int)uVar3 < 1000) {
    return 0;
  }
  (**(code **)(*(int *)this + 0x13c))(this,param_1);
  return 1;
}


/* ==== QWidget::hide @ 002fde34 ==== */

/* QWidget::hide() */

void __thiscall QWidget::hide(QWidget *this)

{
  undefined *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *local_30;
  undefined4 local_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined *local_24;
  undefined4 local_20;
  undefined1 local_1c;
  
  if ((*(uint *)(this + 0x38) & 8) != 0) {
    return;
  }
  (**(code **)(*(int *)this + 0x174))(this,8);
  puVar1 = PTR_qApp_0054b4d4;
  uVar3 = *(uint *)(this + 0x3c);
  if ((uVar3 & 4) != 0) {
    (*(code *)PTR_closePopup_0054e20c)(*(undefined4 *)PTR_qApp_0054b4d4,this);
    uVar3 = *(uint *)(this + 0x3c);
  }
  if ((uVar3 & 2) != 0) {
    (*(code *)PTR_qt_leave_modal_0054a250)(this);
    uVar3 = *(uint *)(this + 0x3c);
  }
  if (((((uVar3 & 1) != 0) && ((uVar3 & 4) == 0)) && (*(int *)(this + 0xc) != 0)) &&
     (iVar4 = (*(code *)PTR_isActiveWindow_00551658)(this), iVar4 != 0)) {
    (**(code **)(**(int **)(this + 0xc) + 0x8c))();
  }
  (*(code *)PTR_hideWindow_0054c8bc)(this);
  if ((*(uint *)(this + 0x38) & 4) == 0) {
    puVar6 = PTR_vtable_0054b060 + 8;
    local_20 = 0x1b;
    local_1c = 0;
    local_24 = puVar6;
    (**(code **)(**(int **)puVar1 + 0x44))(*(int **)puVar1,this,&local_24);
    if (((*(uint *)(this + 0x3c) & 1) == 0) && (iVar4 = *(int *)(this + 0xc), iVar4 != 0)) {
      puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0xc);
      puVar1 = PTR_postEvent_0054c154;
      *puVar2 = puVar6;
      puVar2[1] = 0x48;
      *(undefined1 *)(puVar2 + 2) = 0;
      (*(code *)puVar1)(iVar4,puVar2);
    }
    (*(code *)PTR__QEvent_00551570)(&local_24);
    return;
  }
  iVar4 = *(int *)puVar1;
  *(uint *)(this + 0x38) = *(uint *)(this + 0x38) & 0xfffffffb;
  if ((iVar4 != 0) && (this == *(QWidget **)PTR_focus_widget_0054e610)) {
    (**(code **)(*(int *)this + 0x184))(this,1);
  }
  puVar6 = PTR_vtable_0054a7d8;
  local_30 = PTR_vtable_0054a7d8 + 8;
  local_2c = 0x12;
  local_28 = 0;
  local_27 = 0;
  (**(code **)(**(int **)puVar1 + 0x44))(*(int **)puVar1,this,&local_30);
  if (((*(uint *)(this + 0x3c) & 1) == 0) && (iVar4 = *(int *)(this + 0xc), iVar4 != 0)) {
    puVar2 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0xc);
    puVar1 = PTR_postEvent_0054c154;
    puVar5 = PTR_vtable_0054b060 + 8;
    puVar2[1] = 0x48;
    *puVar2 = puVar5;
    *(undefined1 *)(puVar2 + 2) = 0;
    (*(code *)puVar1)(iVar4,puVar2);
  }
  (*(code *)PTR_sendHideEventsToChildren_0054e4e4)(this,0);
  local_30 = puVar6 + 8;
  (*(code *)PTR__QEvent_0054cfe0)(&local_30);
  return;
}


/* ==== QWidget::reparentFocusWidgets @ 002fe3d0 ==== */

/* QWidget::reparentFocusWidgets(QWidget*) */

void __thiscall QWidget::reparentFocusWidgets(QWidget *this,QWidget *param_1)

{
  undefined *puVar1;
  QWidget *pQVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined4 *puVar8;
  
  pQVar2 = (QWidget *)(*(code *)PTR_topLevelWidget_0054aa64)();
  if (pQVar2 != param_1) {
    if (param_1 == (QWidget *)0x0) {
      uVar4 = (*(code *)PTR_focusData_0054f918)(this);
    }
    else {
      iVar3 = (*(code *)PTR_topData_00549d40)(param_1);
      iVar3 = *(int *)(iVar3 + 0xc);
      uVar4 = (*(code *)PTR_focusData_0054f918)(this);
      if (iVar3 != 0) {
        (*(code *)PTR_first_005514c0)(iVar3);
        piVar7 = *(int **)(iVar3 + 0x10);
        do {
          if (piVar7 != (int *)0x0) {
            for (pQVar2 = (QWidget *)*piVar7; pQVar2 != (QWidget *)0x0;
                pQVar2 = *(QWidget **)(pQVar2 + 0xc)) {
              if (this == pQVar2) goto LAB_002fe5f4;
            }
          }
          if (this == (QWidget *)0x0) {
LAB_002fe5f4:
            iVar5 = (*(code *)PTR_take_0054e43c)(iVar3);
            iVar6 = 0;
            if (*(int **)(iVar3 + 0x24) != (int *)0x0) {
              iVar6 = **(int **)(iVar3 + 0x24);
            }
            if (iVar6 == iVar5) {
              (*(code *)PTR_clearFocus_00549908)(iVar5);
            }
            if ((*(uint *)(this + 0x3c) & 1) == 0) {
              (*(code *)PTR_append_0054d92c)(uVar4,iVar5);
            }
          }
          else {
            (*(code *)PTR_next_0054dc64)(iVar3);
          }
          piVar7 = *(int **)(iVar3 + 0x10);
        } while ((piVar7 != (int *)0x0) && (*piVar7 != 0));
      }
    }
    iVar3 = (*(code *)PTR_findRef_0054c4f4)(uVar4,this,1);
    if (iVar3 < 0) {
      (*(code *)PTR_append_0054d92c)(uVar4,this);
    }
    if (((((*(uint *)(this + 0x3c) & 1) == 0) && (*(int *)(this + 0x70) != 0)) &&
        (iVar3 = *(int *)(*(int *)(this + 0x70) + 0x14), iVar3 != 0)) &&
       (puVar8 = *(undefined4 **)(iVar3 + 0xc), puVar8 != (undefined4 *)0x0)) {
      (*(code *)PTR__QGListIterator_00548818)(puVar8 + 8);
      puVar1 = PTR_clear_00549828;
      *puVar8 = PTR_vtable_0054dca8 + 8;
      (*(code *)puVar1)(puVar8);
      puVar1 = PTR_clear_00549828;
      *puVar8 = PTR_vtable_0054a918 + 8;
      (*(code *)puVar1)(puVar8);
      (*(code *)PTR__QGList_0054f600)(puVar8);
      (*(code *)PTR_operator_delete_0054f0c8)(puVar8);
      *(undefined4 *)(*(int *)(*(int *)(this + 0x70) + 0x14) + 0xc) = 0;
    }
  }
  return;
}


/* ==== QLineEdit::mouseMoveEvent @ 0033f000 ==== */

/* QLineEdit::mouseMoveEvent(QMouseEvent*) */

void __thiscall QLineEdit::mouseMoveEvent(QLineEdit *this,QMouseEvent *param_1)

{
  QLineEdit QVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar3 = (*(code *)PTR_composeMode_00549d78)();
  if ((iVar3 == 0) && ((*(ushort *)(param_1 + 0x20) & 1) != 0)) {
    iVar3 = (*(code *)PTR_frame_005492d8)(this);
    if (iVar3 == 0) {
      iVar3 = 2;
    }
    else {
      iVar3 = (*(code *)PTR_frameW_0054f314)(this);
      iVar3 = iVar3 << 1;
    }
    puVar2 = PTR_xPosToCursorPos_0054f7a8;
    QVar1 = (QLineEdit)(*(int *)(param_1 + 0xc) < iVar3);
    if ((!(bool)QVar1) &&
       (*(int *)(param_1 + 0xc) <= ((*(int *)(this + 0x54) - *(int *)(this + 0x4c)) + 1) - iVar3)) {
      this[0xb9] = (QLineEdit)0x0;
      uVar4 = (*(code *)puVar2)(this);
      uVar5 = *(undefined4 *)(this + 0xb4);
      (*(code *)PTR_newMark_0054d874)(this,uVar4,0);
                    /* WARNING: Could not recover jumptable at 0x0033f190. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_repaintArea_00551628)(this,uVar5,uVar4);
      return;
    }
    if (this[0xb9] == (QLineEdit)0x0) {
      this[0xb9] = (QLineEdit)0x1;
      this[0xba] = QVar1;
      if ((bool)QVar1) {
        iVar3 = 0;
      }
      else {
        iVar3 = (*(int *)(this + 0x54) - *(int *)(this + 0x4c)) + 1;
      }
      uVar4 = (*(code *)PTR_xPosToCursorPos_0054f7a8)(this,iVar3);
      (*(code *)PTR_newMark_0054d874)(this,uVar4,0);
                    /* WARNING: Could not recover jumptable at 0x0033f110. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_start_0054e8d0)(*(int *)(this + 0xa0) + 0x44,0x28,0);
      return;
    }
  }
  return;
}


/* ==== QLineEdit::~QLineEdit @ 0033fd64 ==== */

/* QLineEdit::~QLineEdit() */

void __thiscall QLineEdit::~QLineEdit(QLineEdit *this)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int *piVar4;
  int *piVar5;
  undefined *puVar6;
  int *piVar7;
  int *piVar8;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar6 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054cddc + 0x1bc;
  *(undefined **)this = PTR_vtable_0054cddc + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar6)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar6 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  iVar1 = *(int *)(this + 0xa0);
  if (*(int **)(iVar1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(iVar1 + 0x10) + 4))();
    iVar1 = *(int *)(this + 0xa0);
    if (iVar1 == 0) goto LAB_00340044;
  }
  piVar8 = *(int **)(iVar1 + 0xb4);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar7 = *(int **)piVar8[1];
    piVar5 = piVar7;
    if ((int *)piVar8[1] != piVar7) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar6 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        *piVar4 = iVar2 + -1;
        piVar7 = (int *)*piVar5;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar6)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar7;
      } while ((int *)piVar8[1] != piVar7);
    }
    if (piVar7 != (int *)0x0) {
      piVar5 = (int *)piVar7[2];
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)(piVar5);
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar7);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  piVar8 = *(int **)(iVar1 + 0xb0);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar7 = *(int **)piVar8[1];
    piVar5 = piVar7;
    if ((int *)piVar8[1] != piVar7) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar6 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        piVar7 = (int *)*piVar5;
        *piVar4 = iVar2 + -1;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar6)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar7;
      } while ((int *)piVar8[1] != piVar7);
    }
    if (piVar7 != (int *)0x0) {
      piVar5 = *(int **)((int)piVar7 + 8);
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar7);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x70);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x44);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x18);
  (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
LAB_00340044:
  piVar8 = *(int **)(this + 0x9c);
  iVar1 = *piVar8;
  *piVar8 = iVar1 + -1;
  if (iVar1 + -1 == 0) {
    if (piVar8 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR__QWidget_0054b688)(this);
  return;
}


/* ==== QLineEdit::~QLineEdit @ 003401dc ==== */

/* QLineEdit::~QLineEdit() */

void __thiscall QLineEdit::~QLineEdit(QLineEdit *this)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  undefined *puVar7;
  int *piVar8;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar7 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054cddc + 0x1bc;
  *(undefined **)this = PTR_vtable_0054cddc + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar7)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar7 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  iVar1 = *(int *)(this + 0xa0);
  if (*(int **)(iVar1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(iVar1 + 0x10) + 4))();
    iVar1 = *(int *)(this + 0xa0);
    if (iVar1 == 0) goto LAB_003404bc;
  }
  piVar8 = *(int **)(iVar1 + 0xb4);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar6 = *(int **)piVar8[1];
    piVar5 = piVar6;
    if ((int *)piVar8[1] != piVar6) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar7 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        piVar6 = (int *)*piVar5;
        *piVar4 = iVar2 + -1;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar7)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar6;
      } while ((int *)piVar8[1] != piVar6);
    }
    if (piVar6 != (int *)0x0) {
      piVar5 = *(int **)((int)piVar6 + 8);
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  piVar8 = *(int **)(iVar1 + 0xb0);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar6 = *(int **)piVar8[1];
    piVar5 = piVar6;
    if ((int *)piVar8[1] != piVar6) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar7 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        piVar6 = (int *)*piVar5;
        *piVar4 = iVar2 + -1;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar7)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar6;
      } while ((int *)piVar8[1] != piVar6);
    }
    if (piVar6 != (int *)0x0) {
      piVar5 = *(int **)((int)piVar6 + 8);
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x70);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x44);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x18);
  (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
LAB_003404bc:
  piVar8 = *(int **)(this + 0x9c);
  iVar1 = *piVar8;
  *piVar8 = iVar1 + -1;
  if (iVar1 + -1 == 0) {
    if (piVar8 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR__QWidget_0054b688)(this);
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QLineEdit::~QLineEdit @ 0034066c ==== */

/* QLineEdit::~QLineEdit() */

void __thiscall QLineEdit::~QLineEdit(QLineEdit *this)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  undefined *puVar7;
  int *piVar8;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar7 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054cddc + 0x1bc;
  *(undefined **)this = PTR_vtable_0054cddc + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar7)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar7 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar7;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  iVar1 = *(int *)(this + 0xa0);
  if (*(int **)(iVar1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(iVar1 + 0x10) + 4))();
    iVar1 = *(int *)(this + 0xa0);
    if (iVar1 == 0) goto LAB_0034094c;
  }
  piVar8 = *(int **)(iVar1 + 0xb4);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar6 = *(int **)piVar8[1];
    piVar5 = piVar6;
    if ((int *)piVar8[1] != piVar6) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar7 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        piVar6 = (int *)*piVar5;
        *piVar4 = iVar2 + -1;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar7)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar6;
      } while ((int *)piVar8[1] != piVar6);
    }
    if (piVar6 != (int *)0x0) {
      piVar5 = *(int **)((int)piVar6 + 8);
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  piVar8 = *(int **)(iVar1 + 0xb0);
  iVar2 = *piVar8;
  *piVar8 = iVar2 + -1;
  if ((iVar2 + -1 == 0) && (piVar8 != (int *)0x0)) {
    piVar6 = *(int **)piVar8[1];
    piVar5 = piVar6;
    if ((int *)piVar8[1] != piVar6) {
      do {
        puVar3 = PTR_shared_null_0054e894;
        puVar7 = PTR_deleteSelf_0054db6c;
        piVar4 = (int *)piVar5[2];
        iVar2 = *piVar4;
        piVar6 = (int *)*piVar5;
        *piVar4 = iVar2 + -1;
        if (iVar2 + -1 == 0) {
          if (piVar4 == *(int **)puVar3) {
            *(undefined4 *)puVar3 = 0;
          }
          (*(code *)puVar7)(piVar4);
        }
        (*(code *)PTR_operator_delete_0054f0c8)(piVar5);
        piVar5 = piVar6;
      } while ((int *)piVar8[1] != piVar6);
    }
    if (piVar6 != (int *)0x0) {
      piVar5 = *(int **)((int)piVar6 + 8);
      iVar2 = *piVar5;
      *piVar5 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (piVar5 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_operator_delete_0054f0c8)(piVar6);
    }
    (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
  }
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x70);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x44);
  (*(code *)PTR__QTimer_00551bd8)(iVar1 + 0x18);
  (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
LAB_0034094c:
  piVar8 = *(int **)(this + 0x9c);
  iVar1 = *piVar8;
  *piVar8 = iVar1 + -1;
  if (iVar1 + -1 == 0) {
    if (piVar8 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR__QWidget_0054b688)(this);
  return;
}


/* ==== QLineEdit::~QLineEdit @ 003464b0 ==== */

/* non-virtual thunk to QLineEdit::~QLineEdit() */

void __thiscall QLineEdit::~QLineEdit(QLineEdit *this)

{
                    /* WARNING: Could not recover jumptable at 0x003464cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(PTR_LAB_00548734 + 0x1dc))(this + -0x24);
  return;
}


/* ==== QLineEdit::~QLineEdit @ 003464d4 ==== */

/* non-virtual thunk to QLineEdit::~QLineEdit() */

void __thiscall QLineEdit::~QLineEdit(QLineEdit *this)

{
                    /* WARNING: Could not recover jumptable at 0x003464f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(PTR_LAB_00548734 + 0x66c))(this + -0x24);
  return;
}


/* ==== QMultiLineEdit::textLine @ 003852d4 ==== */

/* QMultiLineEdit::textLine(int) const */

int QMultiLineEdit::textLine(int param_1)

{
  int *piVar1;
  int in_a1;
  
  piVar1 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(in_a1 + 0x104));
  if ((piVar1 == (int *)0x0) || (piVar1 = (int *)*piVar1, piVar1 == (int *)0x0)) {
    (*(code *)PTR_QString_0054e1c4)(param_1,PTR_null_0054a4d0);
    return param_1;
  }
  if ((*piVar1 == 0) || (*(int *)(*piVar1 + 4) != 0)) {
    (*(code *)PTR_QString_0054e1c4)(param_1,piVar1);
    return param_1;
  }
  (*(code *)PTR_fromLatin1_0054e274)
            (param_1,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d8,0xffffffff);
  return param_1;
}


/* ==== QMultiLineEdit::~QMultiLineEdit @ 003869dc ==== */

/* QMultiLineEdit::~QMultiLineEdit() */

void __thiscall QMultiLineEdit::~QMultiLineEdit(QMultiLineEdit *this)

{
  int iVar1;
  int *piVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar4 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054c4c4 + 0x284;
  *(undefined **)this = PTR_vtable_0054c4c4 + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar4)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar4 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  piVar2 = *(int **)(this + 0x104);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 0xc))(piVar2);
  }
  iVar1 = *(int *)(this + 0x108);
  if (iVar1 != 0) {
    (*(code *)PTR__QPixmap_00551cf4)(iVar1 + 0x28c);
    puVar4 = PTR_clear_00549828;
    puVar3 = PTR_vtable_00550664 + 8;
    *(undefined **)(iVar1 + 100) = puVar3;
    (*(code *)puVar4)(iVar1 + 100);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 100);
    puVar4 = PTR_clear_00549828;
    *(undefined **)(iVar1 + 0x44) = puVar3;
    (*(code *)puVar4)(iVar1 + 0x44);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 0x44);
    (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
  }
  (*(code *)PTR__QTableView_0054de04)(this);
  return;
}


/* ==== QMultiLineEdit::~QMultiLineEdit @ 003871ac ==== */

/* QMultiLineEdit::~QMultiLineEdit() */

void __thiscall QMultiLineEdit::~QMultiLineEdit(QMultiLineEdit *this)

{
  int iVar1;
  int *piVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar4 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054c4c4 + 0x284;
  *(undefined **)this = PTR_vtable_0054c4c4 + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar4)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar4 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  piVar2 = *(int **)(this + 0x104);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 0xc))(piVar2);
  }
  iVar1 = *(int *)(this + 0x108);
  if (iVar1 != 0) {
    (*(code *)PTR__QPixmap_00551cf4)(iVar1 + 0x28c);
    puVar4 = PTR_clear_00549828;
    puVar3 = PTR_vtable_00550664 + 8;
    *(undefined **)(iVar1 + 100) = puVar3;
    (*(code *)puVar4)(iVar1 + 100);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 100);
    puVar4 = PTR_clear_00549828;
    *(undefined **)(iVar1 + 0x44) = puVar3;
    (*(code *)puVar4)(iVar1 + 0x44);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 0x44);
    (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
  }
  (*(code *)PTR__QTableView_0054de04)(this);
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QMultiLineEdit::~QMultiLineEdit @ 003873b0 ==== */

/* QMultiLineEdit::~QMultiLineEdit() */

void __thiscall QMultiLineEdit::~QMultiLineEdit(QMultiLineEdit *this)

{
  int iVar1;
  int *piVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  puVar4 = PTR_hasFocus_00550dd0;
  puVar3 = PTR_vtable_0054c4c4 + 0x284;
  *(undefined **)this = PTR_vtable_0054c4c4 + 8;
  *(undefined **)(this + 0x24) = puVar3;
  iVar1 = (*(code *)puVar4)();
  if (iVar1 != 0) {
    (*(code *)PTR_QCString_0054ab24)
              (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
    (*(code *)PTR_send_0054e530)(local_20,local_28);
    puVar4 = PTR_vtable_0054946c + 8;
    local_28[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_28);
    local_20[0] = puVar4;
    (*(code *)PTR__QGArray_0054a964)(local_20);
  }
  piVar2 = *(int **)(this + 0x104);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 0xc))(piVar2);
  }
  iVar1 = *(int *)(this + 0x108);
  if (iVar1 != 0) {
    (*(code *)PTR__QPixmap_00551cf4)(iVar1 + 0x28c);
    puVar4 = PTR_clear_00549828;
    puVar3 = PTR_vtable_00550664 + 8;
    *(undefined **)(iVar1 + 100) = puVar3;
    (*(code *)puVar4)(iVar1 + 100);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 100);
    puVar4 = PTR_clear_00549828;
    *(undefined **)(iVar1 + 0x44) = puVar3;
    (*(code *)puVar4)(iVar1 + 0x44);
    (*(code *)PTR__QGList_0054f600)(iVar1 + 0x44);
    (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
  }
  (*(code *)PTR__QTableView_0054de04)(this);
  return;
}


/* ==== QMultiLineEdit::textWidth @ 00387ef4 ==== */

/* QMultiLineEdit::textWidth(QString const&) */

int __thiscall QMultiLineEdit::textWidth(QMultiLineEdit *this,QString *param_1)

{
  int iVar1;
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [12];
  
  if ((*(int *)param_1 == 0) || (iVar1 = 0, *(int *)(*(int *)param_1 + 4) != 0)) {
    (*(code *)PTR_QFont_0054a37c)(auStack_28,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_24,auStack_28);
    iVar1 = (*(code *)(PTR_LAB_00548744 + 0x7c5c))
                      (auStack_24,param_1,0,*(undefined4 *)(*(int *)param_1 + 0xc),
                       *(undefined4 *)(*(int *)(this + 0x108) + 0x10));
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_24);
    (*(code *)PTR__QFont_0054bc80)(auStack_28);
  }
  return iVar1 + *(int *)(*(int *)(this + 0x108) + 0x30) * 2 +
                 *(int *)(*(int *)(this + 0x108) + 0x34);
}


/* ==== QMultiLineEdit::QMultiLineEdit @ 00388010 ==== */

/* QMultiLineEdit::QMultiLineEdit(QWidget*, char const*) */

void __thiscall QMultiLineEdit::QMultiLineEdit(QMultiLineEdit *this,QWidget *param_1,char *param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  int *piVar8;
  int iVar9;
  undefined4 uVar10;
  undefined2 *puVar11;
  int *local_40;
  int *local_3c;
  undefined1 auStack_38 [4];
  undefined1 auStack_34 [12];
  
  (*(code *)PTR_QTableView_0054eec0)();
  puVar1 = PTR_operator_new_00549ef4;
  puVar3 = PTR_vtable_0054c4c4 + 8;
  *(undefined **)(this + 0x24) = PTR_vtable_0054c4c4 + 0x284;
  *(undefined **)this = puVar3;
  puVar4 = (undefined1 *)(*(code *)puVar1)(0x2c8);
  puVar1 = PTR_QGList_00549770;
  *(undefined4 *)(puVar4 + 0x30) = 3;
  *puVar4 = 0;
  puVar4[1] = 0;
  *(undefined4 *)(puVar4 + 4) = 0;
  *(undefined4 *)(puVar4 + 0x10) = 1;
  *(undefined4 *)(puVar4 + 0x18) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x1c) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x20) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x24) = 0;
  *(undefined4 *)(puVar4 + 0x28) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x2c) = 0;
  *(undefined4 *)(puVar4 + 0x34) = 0;
  *(undefined4 *)(puVar4 + 0x38) = 0;
  *(undefined4 *)(puVar4 + 0x3c) = 0;
  puVar4[0x40] = 0;
  puVar4[0x41] = 0;
  (*(code *)puVar1)(puVar4 + 0x44);
  puVar1 = PTR_QGList_00549770;
  puVar3 = PTR_vtable_00550664 + 8;
  *(undefined **)(puVar4 + 0x44) = puVar3;
  (*(code *)puVar1)(puVar4 + 100);
  puVar1 = PTR_QPixmap_0054adc8;
  puVar11 = (undefined2 *)(puVar4 + 0x28c);
  *(undefined4 *)(puVar4 + 0x88) = 0x100;
  *(undefined **)(puVar4 + 100) = puVar3;
  puVar4[0x84] = 1;
  (*(code *)puVar1)(puVar11);
  iVar5 = 0x100;
  *(undefined4 *)(puVar4 + 0x2b0) = 0xffffffff;
  puVar4[0x68] = 1;
  *(undefined4 *)(puVar4 + 0x29c) = 0;
  *(undefined4 *)(puVar4 + 0x2a0) = 0;
  puVar4[0x48] = 1;
  do {
    puVar11 = puVar11 + -1;
    iVar5 = iVar5 + -1;
    *puVar11 = 0;
    puVar1 = PTR_QFont_0054a37c;
  } while (iVar5 != 0);
  *(undefined1 **)(this + 0x108) = puVar4;
  (*(code *)puVar1)(auStack_38,this + 0x68);
  (*(code *)PTR_QFontMetrics_00550b7c)(auStack_34,auStack_38);
  (*(code *)PTR__QFont_0054bc80)(auStack_38);
  puVar2 = PTR_UINT_005486a0;
  uVar6 = (*(code *)PTR_lineSpacing_00551e64)(auStack_34);
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  (*(code *)PTR_setCellHeight_0054da90)(this,uVar6);
  (*(code *)PTR_setNumCols_0054ed08)(this,1);
  puVar7 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x20);
  (*(code *)PTR_QGList_00549770)(puVar7);
  puVar3 = PTR_setTableFlags_0054f250;
  *puVar7 = PTR_vtable_0054e8b0 + 8;
  *(undefined1 *)(puVar7 + 1) = 1;
  *(undefined4 **)(this + 0x104) = puVar7;
  *(undefined4 *)(this + 0x114) = 0;
  *(undefined4 *)(this + 0x118) = 0;
  *(undefined4 *)(this + 300) = 0;
  (*(code *)puVar3)(this,0x410c);
  (*(code *)PTR_setFrameStyle_0055066c)(this,0x33);
  (*(code *)PTR_setBackgroundMode_0055044c)(this,0xb);
  puVar3 = PTR_setKeyCompression_0054eb20;
  *(uint *)(this + 0x3c) = *(uint *)(this + 0x3c) | 0x100000;
  (*(code *)puVar3)(this,1);
  (*(code *)PTR_setFocusPolicy_005509ec)(this,7);
  (*(code *)PTR_setCursor_00551654)(this,*(undefined4 *)PTR_ibeamCursor_0054a16c);
  piVar8 = (int *)(*(code *)PTR_verticalScrollBar_00549cf4)(this);
  uVar6 = *(undefined4 *)PTR_arrowCursor_00549728;
  (**(code **)(*piVar8 + 0x68))(piVar8,uVar6);
  piVar8 = (int *)(*(code *)PTR_horizontalScrollBar_0054dc6c)(this);
  (**(code **)(*piVar8 + 0x68))(piVar8,uVar6);
  puVar3 = PTR_operator_new_00549ef4;
  this[0x10c] = (QMultiLineEdit)0x0;
  this[0x100] = (QMultiLineEdit)0x0;
  this[0x10e] = (QMultiLineEdit)0x0;
  this[0x10f] = (QMultiLineEdit)0x0;
  this[0x110] = (QMultiLineEdit)0x0;
  this[0x111] = (QMultiLineEdit)0x0;
  this[0x112] = (QMultiLineEdit)0x0;
  this[0x113] = (QMultiLineEdit)0x0;
  *(undefined4 *)(this + 0x11c) = 0;
  *(undefined4 *)(this + 0x120) = 0;
  *(undefined4 *)(this + 0x124) = 0;
  *(undefined4 *)(this + 0x128) = 0;
  iVar9 = *(int *)(this + 0x108);
  uVar6 = (*(code *)puVar3)(0x2c);
  (*(code *)PTR_QTimer_0054de98)(uVar6,this,0);
  iVar5 = *(int *)(this + 0x108);
  *(undefined4 *)(iVar9 + 0x2a4) = uVar6;
  (*(code *)PTR_connect_00550130)
            (*(undefined4 *)(iVar5 + 0x2a4),puVar2 + -0xb34,this,
             PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35c0);
  iVar9 = *(int *)(this + 0x108);
  uVar6 = (*(code *)PTR_operator_new_00549ef4)(0x2c);
  (*(code *)PTR_QTimer_0054de98)(uVar6,this,0);
  puVar3 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  iVar5 = *(int *)(this + 0x108);
  *(undefined4 *)(iVar9 + 0x2a8) = uVar6;
  (*(code *)PTR_connect_00550130)
            (*(undefined4 *)(iVar5 + 0x2a8),puVar2 + -0xb34,this,puVar3 + -0x35a8);
  puVar3 = PTR_fromLatin1_0054e274;
  *(undefined4 *)(*(int *)(this + 0x108) + 8) = 0;
  this[0x10d] = (QMultiLineEdit)0x1;
  (*(code *)puVar3)(&local_3c,puVar1 + -0x35d8,0xffffffff);
  uVar6 = (*(code *)PTR_textWidth_0054ed90)(this,&local_3c);
  iVar5 = *local_3c;
  *local_3c = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_3c == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  uVar10 = *(undefined4 *)(this + 0x104);
  (*(code *)PTR_fromLatin1_0054e274)(&local_40,puVar1 + -0x35d8,0xffffffff);
  iVar5 = (*(code *)PTR_operator_new_00549ef4)(0xc);
  (*(code *)PTR_QString_0054e1c4)(iVar5,&local_40);
  puVar1 = PTR_append_0054d92c;
  *(undefined1 *)(iVar5 + 8) = 1;
  *(undefined4 *)(iVar5 + 4) = uVar6;
  (*(code *)puVar1)(uVar10,iVar5);
  iVar5 = *local_40;
  *local_40 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_40 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_setNumRowsAndTruncate_0054f23c)(this);
  (*(code *)PTR_setWidth_0054acc4)(this,uVar6);
  (*(code *)PTR_setAcceptDrops_0054b210)(this,1);
  if (*(uint *)(*(int *)(this + 0x108) + 0x18) < 7) {
    (*(code *)PTR_setSizePolicy_0054f9b8)(this,7);
  }
  else {
    (*(code *)PTR_setSizePolicy_0054f9b8)(this,0x1c7);
  }
  puVar3 = PTR_connect_00550130;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  this[0x13c] = (QMultiLineEdit)0x1;
  *(undefined2 *)(this + 0x138) = 0x3fff;
  *(undefined2 *)(this + 0x13a) = 0;
  *(undefined4 *)(this + 0x140) = 0;
  *(undefined4 *)(this + 0x144) = 0;
  (*(code *)puVar3)(this,puVar1 + -0x3590,this,puVar1 + -0x356c);
  (*(code *)PTR__QFontMetrics_0054e714)(auStack_34);
  return;
}


/* ==== QMultiLineEdit::QMultiLineEdit @ 00388678 ==== */

/* QMultiLineEdit::QMultiLineEdit(QWidget*, char const*) */

void __thiscall QMultiLineEdit::QMultiLineEdit(QMultiLineEdit *this,QWidget *param_1,char *param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  int *piVar8;
  int iVar9;
  undefined4 uVar10;
  undefined2 *puVar11;
  int *local_40;
  int *local_3c;
  undefined1 auStack_38 [4];
  undefined1 auStack_34 [12];
  
  (*(code *)PTR_QTableView_0054eec0)();
  puVar1 = PTR_operator_new_00549ef4;
  puVar3 = PTR_vtable_0054c4c4 + 8;
  *(undefined **)(this + 0x24) = PTR_vtable_0054c4c4 + 0x284;
  *(undefined **)this = puVar3;
  puVar4 = (undefined1 *)(*(code *)puVar1)(0x2c8);
  puVar1 = PTR_QGList_00549770;
  *(undefined4 *)(puVar4 + 0x30) = 3;
  *puVar4 = 0;
  puVar4[1] = 0;
  *(undefined4 *)(puVar4 + 4) = 0;
  *(undefined4 *)(puVar4 + 0x10) = 1;
  *(undefined4 *)(puVar4 + 0x18) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x1c) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x20) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x24) = 0;
  *(undefined4 *)(puVar4 + 0x28) = 0xffffffff;
  *(undefined4 *)(puVar4 + 0x2c) = 0;
  *(undefined4 *)(puVar4 + 0x34) = 0;
  *(undefined4 *)(puVar4 + 0x38) = 0;
  *(undefined4 *)(puVar4 + 0x3c) = 0;
  puVar4[0x40] = 0;
  puVar4[0x41] = 0;
  (*(code *)puVar1)(puVar4 + 0x44);
  puVar1 = PTR_QGList_00549770;
  puVar3 = PTR_vtable_00550664 + 8;
  *(undefined **)(puVar4 + 0x44) = puVar3;
  (*(code *)puVar1)(puVar4 + 100);
  puVar1 = PTR_QPixmap_0054adc8;
  puVar11 = (undefined2 *)(puVar4 + 0x28c);
  *(undefined4 *)(puVar4 + 0x88) = 0x100;
  *(undefined **)(puVar4 + 100) = puVar3;
  puVar4[0x84] = 1;
  (*(code *)puVar1)(puVar11);
  iVar5 = 0x100;
  *(undefined4 *)(puVar4 + 0x2b0) = 0xffffffff;
  puVar4[0x68] = 1;
  *(undefined4 *)(puVar4 + 0x29c) = 0;
  *(undefined4 *)(puVar4 + 0x2a0) = 0;
  puVar4[0x48] = 1;
  do {
    puVar11 = puVar11 + -1;
    iVar5 = iVar5 + -1;
    *puVar11 = 0;
    puVar1 = PTR_QFont_0054a37c;
  } while (iVar5 != 0);
  *(undefined1 **)(this + 0x108) = puVar4;
  (*(code *)puVar1)(auStack_38,this + 0x68);
  (*(code *)PTR_QFontMetrics_00550b7c)(auStack_34,auStack_38);
  (*(code *)PTR__QFont_0054bc80)(auStack_38);
  puVar2 = PTR_UINT_005486a0;
  uVar6 = (*(code *)PTR_lineSpacing_00551e64)(auStack_34);
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  (*(code *)PTR_setCellHeight_0054da90)(this,uVar6);
  (*(code *)PTR_setNumCols_0054ed08)(this,1);
  puVar7 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x20);
  (*(code *)PTR_QGList_00549770)(puVar7);
  puVar3 = PTR_setTableFlags_0054f250;
  *puVar7 = PTR_vtable_0054e8b0 + 8;
  *(undefined1 *)(puVar7 + 1) = 1;
  *(undefined4 **)(this + 0x104) = puVar7;
  *(undefined4 *)(this + 0x114) = 0;
  *(undefined4 *)(this + 0x118) = 0;
  *(undefined4 *)(this + 300) = 0;
  (*(code *)puVar3)(this,0x410c);
  (*(code *)PTR_setFrameStyle_0055066c)(this,0x33);
  (*(code *)PTR_setBackgroundMode_0055044c)(this,0xb);
  puVar3 = PTR_setKeyCompression_0054eb20;
  *(uint *)(this + 0x3c) = *(uint *)(this + 0x3c) | 0x100000;
  (*(code *)puVar3)(this,1);
  (*(code *)PTR_setFocusPolicy_005509ec)(this,7);
  (*(code *)PTR_setCursor_00551654)(this,*(undefined4 *)PTR_ibeamCursor_0054a16c);
  piVar8 = (int *)(*(code *)PTR_verticalScrollBar_00549cf4)(this);
  uVar6 = *(undefined4 *)PTR_arrowCursor_00549728;
  (**(code **)(*piVar8 + 0x68))(piVar8,uVar6);
  piVar8 = (int *)(*(code *)PTR_horizontalScrollBar_0054dc6c)(this);
  (**(code **)(*piVar8 + 0x68))(piVar8,uVar6);
  puVar3 = PTR_operator_new_00549ef4;
  this[0x10c] = (QMultiLineEdit)0x0;
  this[0x100] = (QMultiLineEdit)0x0;
  this[0x10e] = (QMultiLineEdit)0x0;
  this[0x10f] = (QMultiLineEdit)0x0;
  this[0x110] = (QMultiLineEdit)0x0;
  this[0x111] = (QMultiLineEdit)0x0;
  this[0x112] = (QMultiLineEdit)0x0;
  this[0x113] = (QMultiLineEdit)0x0;
  *(undefined4 *)(this + 0x11c) = 0;
  *(undefined4 *)(this + 0x120) = 0;
  *(undefined4 *)(this + 0x124) = 0;
  *(undefined4 *)(this + 0x128) = 0;
  iVar9 = *(int *)(this + 0x108);
  uVar6 = (*(code *)puVar3)(0x2c);
  (*(code *)PTR_QTimer_0054de98)(uVar6,this,0);
  iVar5 = *(int *)(this + 0x108);
  *(undefined4 *)(iVar9 + 0x2a4) = uVar6;
  (*(code *)PTR_connect_00550130)
            (*(undefined4 *)(iVar5 + 0x2a4),puVar2 + -0xb34,this,
             PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35c0);
  iVar9 = *(int *)(this + 0x108);
  uVar6 = (*(code *)PTR_operator_new_00549ef4)(0x2c);
  (*(code *)PTR_QTimer_0054de98)(uVar6,this,0);
  puVar3 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  iVar5 = *(int *)(this + 0x108);
  *(undefined4 *)(iVar9 + 0x2a8) = uVar6;
  (*(code *)PTR_connect_00550130)
            (*(undefined4 *)(iVar5 + 0x2a8),puVar2 + -0xb34,this,puVar3 + -0x35a8);
  puVar3 = PTR_fromLatin1_0054e274;
  *(undefined4 *)(*(int *)(this + 0x108) + 8) = 0;
  this[0x10d] = (QMultiLineEdit)0x1;
  (*(code *)puVar3)(&local_3c,puVar1 + -0x35d8,0xffffffff);
  uVar6 = (*(code *)PTR_textWidth_0054ed90)(this,&local_3c);
  iVar5 = *local_3c;
  *local_3c = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_3c == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  uVar10 = *(undefined4 *)(this + 0x104);
  (*(code *)PTR_fromLatin1_0054e274)(&local_40,puVar1 + -0x35d8,0xffffffff);
  iVar5 = (*(code *)PTR_operator_new_00549ef4)(0xc);
  (*(code *)PTR_QString_0054e1c4)(iVar5,&local_40);
  puVar1 = PTR_append_0054d92c;
  *(undefined1 *)(iVar5 + 8) = 1;
  *(undefined4 *)(iVar5 + 4) = uVar6;
  (*(code *)puVar1)(uVar10,iVar5);
  iVar5 = *local_40;
  *local_40 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_40 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_setNumRowsAndTruncate_0054f23c)(this);
  (*(code *)PTR_setWidth_0054acc4)(this,uVar6);
  (*(code *)PTR_setAcceptDrops_0054b210)(this,1);
  if (*(uint *)(*(int *)(this + 0x108) + 0x18) < 7) {
    (*(code *)PTR_setSizePolicy_0054f9b8)(this,7);
  }
  else {
    (*(code *)PTR_setSizePolicy_0054f9b8)(this,0x1c7);
  }
  puVar3 = PTR_connect_00550130;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  this[0x13c] = (QMultiLineEdit)0x1;
  *(undefined2 *)(this + 0x138) = 0x3fff;
  *(undefined2 *)(this + 0x13a) = 0;
  *(undefined4 *)(this + 0x140) = 0;
  *(undefined4 *)(this + 0x144) = 0;
  (*(code *)puVar3)(this,puVar1 + -0x3590,this,puVar1 + -0x356c);
  (*(code *)PTR__QFontMetrics_0054e714)(auStack_34);
  return;
}


/* ==== QMultiLineEdit::pickSpecial @ 00389268 ==== */

/* QMultiLineEdit::pickSpecial(QMimeSource*, bool, QPoint const&) */

QMimeSource * QMultiLineEdit::pickSpecial(QMimeSource *param_1,bool param_2,QPoint *param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined3 in_register_00000015;
  uint in_a3;
  int iVar7;
  undefined4 in_stack_00000010;
  int *local_160;
  int *local_15c;
  int *local_158;
  int *local_154;
  int *local_150;
  int *local_14c;
  undefined *local_148 [7];
  undefined1 auStack_12c [188];
  undefined1 auStack_70 [56];
  int local_38;
  uint local_34;
  int **local_30;
  undefined1 *local_2c;
  
  puVar2 = PTR_shared_null_0054e894;
  local_34 = in_a3 & 0xff;
  if (param_3 != (QPoint *)0x0) {
    local_2c = auStack_12c;
    (*(code *)PTR_QPopupMenu_0054bb10)(local_2c,CONCAT31(in_register_00000015,param_2),0);
    local_14c = *(int **)puVar2;
    if (local_14c == (int *)0x0) {
      local_14c = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
    }
    puVar1 = PTR_QGDict_0054ce58;
    *local_14c = *local_14c + 1;
    (*(code *)puVar1)(local_148,0x11,0,1,0);
    iVar7 = 0;
    local_38 = 0;
    local_148[0] = PTR_vtable_005490d8 + 8;
    local_30 = &local_158;
    while( true ) {
      uVar3 = (**(code **)(*(int *)param_3 + 8))(param_3,iVar7);
      piVar4 = (int *)(*(code *)PTR_operator__005499f0)(&local_14c,uVar3);
      if ((*piVar4 != 0) && (*(int *)(*piVar4 + 4) == 0)) break;
      (*(code *)PTR_fromLatin1_0054e274)
                (&local_160,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + 0x2860,0xffffffff);
      iVar5 = (*(code *)PTR_find_0054e6cc)(&local_14c,&local_160,0,1);
      iVar6 = *local_160;
      *local_160 = iVar6 + -1;
      if (iVar6 + -1 == 0) {
        if (local_160 == *(int **)puVar2) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      if (-1 < iVar5) {
        (*(code *)PTR_left_0054d518)(&local_150,&local_14c,iVar5);
        (*(code *)PTR_operator__0054cdd4)(&local_14c,&local_150);
        iVar5 = *local_150;
        *local_150 = iVar5 + -1;
        if (iVar5 + -1 == 0) {
          if (local_150 == *(int **)puVar2) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
      }
      (*(code *)PTR_left_0054d518)(&local_154,&local_14c,5);
      iVar5 = (*(code *)PTR_operator___00548a6c)(&local_154,PTR_UINT_005486a0 + 0x7050);
      iVar6 = *local_154;
      *local_154 = iVar6 + -1;
      if (iVar6 + -1 == 0) {
        if (local_154 == *(int **)puVar2) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      if (iVar5 == 0) {
LAB_003894f4:
        iVar7 = iVar7 + 1;
      }
      else {
        (*(code *)PTR_mid_0054eb40)(local_30,&local_14c,5,0xffffffff);
        (*(code *)PTR_operator__0054cdd4)(&local_14c,local_30);
        iVar5 = *local_158;
        *local_158 = iVar5 + -1;
        if (iVar5 + -1 == 0) {
          if (local_158 == *(int **)puVar2) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
        iVar5 = (*(code *)PTR_look_string_0054b668)(local_148,&local_14c,0,0);
        if (iVar5 != 0) goto LAB_003894f4;
        (*(code *)PTR_look_string_0054b668)(local_148,&local_14c,1,1);
        (*(code *)PTR_insertItem_0054e8a8)(auStack_70,&local_14c,iVar7,0xffffffff);
        iVar7 = iVar7 + 1;
        local_38 = local_38 + 1;
      }
    }
    if (local_38 != 0) {
      if ((local_38 == 1) && (local_34 == 0)) {
        iVar7 = (*(code *)PTR_idAt_0054c384)(auStack_70,0);
      }
      else {
        iVar7 = (*(code *)PTR_exec_0054f344)(local_2c,in_stack_00000010,0);
      }
      if (-1 < iVar7) {
        (*(code *)PTR_text_0054a45c)(&local_15c,auStack_70,iVar7);
        uVar3 = (*(code *)PTR_latin1_0054f874)(&local_15c);
        (*(code *)PTR_QCString_0054ab24)(param_1,uVar3);
        iVar7 = *local_15c;
        *local_15c = iVar7 + -1;
        if (iVar7 + -1 == 0) {
          if (local_15c == *(int **)puVar2) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
        local_148[0] = PTR_vtable_005490d8 + 8;
        (*(code *)PTR_clear_00548a5c)(local_148);
        (*(code *)PTR__QGDict_0055089c)(local_148);
        iVar7 = *local_14c;
        *local_14c = iVar7 + -1;
        if (iVar7 + -1 == 0) {
          if (local_14c == *(int **)puVar2) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
        (*(code *)PTR__QPopupMenu_0054cc18)(local_2c);
        return param_1;
      }
    }
    local_148[0] = PTR_vtable_005490d8 + 8;
    (*(code *)PTR_clear_00548a5c)(local_148);
    (*(code *)PTR__QGDict_0055089c)(local_148);
    iVar7 = *local_14c;
    *local_14c = iVar7 + -1;
    if (iVar7 + -1 == 0) {
      if (local_14c == *(int **)puVar2) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR__QPopupMenu_0054cc18)(local_2c);
  }
  (*(code *)PTR_QGArray_0054a59c)(param_1);
  *(undefined **)param_1 = PTR_vtable_0054e5a8 + 8;
  return param_1;
}


/* ==== QMultiLineEdit::mapFromView @ 0038e214 ==== */

/* QMultiLineEdit::mapFromView(int, int) */

int __thiscall QMultiLineEdit::mapFromView(QMultiLineEdit *this,int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_38 [4];
  int *local_34;
  undefined1 auStack_30 [16];
  
  (*(code *)PTR_stringShown_00548d58)(&local_34,this);
  if ((local_34 == (int *)0x0) || (local_34[1] != 0)) {
    (*(code *)PTR_QFont_0054a37c)(auStack_38,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_30,auStack_38);
    (*(code *)PTR__QFont_0054bc80)(auStack_38);
    iVar3 = *(int *)(this + 0x108);
    iVar3 = (*(code *)(PTR_LAB_00548748 + -0x7320))
                      (&local_34,auStack_30,param_1 - *(int *)(iVar3 + 0x30),
                       ((int)*(short *)(this + 0xda) + *(int *)(iVar3 + 0x30) * -2) -
                       *(int *)(iVar3 + 0x34),*(undefined4 *)(iVar3 + 0x10));
    puVar1 = (undefined4 *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(this + 0x104),param_2);
    if ((((puVar1 != (undefined4 *)0x0) && (piVar4 = (int *)*puVar1, piVar4 != (int *)0x0)) &&
        ((char)piVar4[2] == '\0')) && ((iVar3 == *(int *)(*piVar4 + 0xc) && (0 < iVar3)))) {
      iVar3 = iVar3 + -1;
    }
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_30);
  }
  else {
    iVar3 = 0;
  }
  iVar2 = *local_34;
  *local_34 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_34 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return iVar3;
}


/* ==== QMultiLineEdit::textWidth @ 003951c0 ==== */

/* QMultiLineEdit::textWidth(int) */

undefined4 __thiscall QMultiLineEdit::textWidth(QMultiLineEdit *this,int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int *local_18 [2];
  
  if (*(int *)(*(int *)(this + 0x108) + 0x38) == 2) {
    (*(code *)PTR_stringShown_00548d58)(local_18,this,param_1);
    uVar5 = (*(code *)PTR_textWidth_0054ed90)(this,local_18);
    puVar2 = PTR_shared_null_0054e894;
    puVar1 = PTR_deleteSelf_0054db6c;
    iVar4 = *local_18[0];
    *local_18[0] = iVar4 + -1;
    if (iVar4 + -1 == 0) {
      if (local_18[0] == *(int **)puVar2) {
        *(undefined4 *)puVar2 = 0;
      }
      (*(code *)puVar1)(local_18[0]);
      return uVar5;
    }
  }
  else {
    uVar5 = 0;
    piVar3 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(this + 0x104));
    if ((piVar3 != (int *)0x0) && (*piVar3 != 0)) {
      uVar5 = *(undefined4 *)(*piVar3 + 4);
    }
  }
  return uVar5;
}


/* ==== QList<QMultiLineEdit::QMultiLineEditRow>::clear @ 003961c0 ==== */

/* QList<QMultiLineEdit::QMultiLineEditRow>::clear() */

void __thiscall
QList<QMultiLineEdit::QMultiLineEditRow>::clear(QList<QMultiLineEdit::QMultiLineEditRow> *this)

{
  (*(code *)PTR_clear_00549828)();
  return;
}


/* ==== QMultiLineEditCommand::~QMultiLineEditCommand @ 003962c0 ==== */

/* QMultiLineEditCommand::~QMultiLineEditCommand() */

void __thiscall QMultiLineEditCommand::~QMultiLineEditCommand(QMultiLineEditCommand *this)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = PTR_operator_delete_0054f0c8;
                    /* WARNING: Could not recover jumptable at 0x003962d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  *(undefined **)this = PTR_vtable_0054eabc + 8;
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


/* ==== QMultiLineEditCommand::~QMultiLineEditCommand @ 003962e0 ==== */

/* QMultiLineEditCommand::~QMultiLineEditCommand() */

void __thiscall QMultiLineEditCommand::~QMultiLineEditCommand(QMultiLineEditCommand *this)

{
  *(undefined **)this = PTR_vtable_0054eabc + 8;
  return;
}


/* ==== QList<QMultiLineEdit::QMultiLineEditRow>::count @ 003964b0 ==== */

/* QList<QMultiLineEdit::QMultiLineEditRow>::count() const */

undefined4 __thiscall
QList<QMultiLineEdit::QMultiLineEditRow>::count(QList<QMultiLineEdit::QMultiLineEditRow> *this)

{
  return *(undefined4 *)(this + 0x18);
}


/* ==== QList<QMultiLineEdit::QMultiLineEditRow>::~QList @ 0039651c ==== */

/* QList<QMultiLineEdit::QMultiLineEditRow>::~QList() */

void __thiscall
QList<QMultiLineEdit::QMultiLineEditRow>::~QList(QList<QMultiLineEdit::QMultiLineEditRow> *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_clear_00549828;
  *(undefined **)this = PTR_vtable_0054e8b0 + 8;
  (*(code *)puVar1)();
  (*(code *)PTR__QGList_0054f600)(this);
                    /* WARNING: Could not recover jumptable at 0x0039657c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QList<QMultiLineEdit::QMultiLineEditRow>::~QList @ 00396654 ==== */

/* QList<QMultiLineEdit::QMultiLineEditRow>::~QList() */

void __thiscall
QList<QMultiLineEdit::QMultiLineEditRow>::~QList(QList<QMultiLineEdit::QMultiLineEditRow> *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_clear_00549828;
  *(undefined **)this = PTR_vtable_0054e8b0 + 8;
  (*(code *)puVar1)();
                    /* WARNING: Could not recover jumptable at 0x0039669c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QGList_0054f600)(this);
  return;
}


/* ==== QMultiLineEdit::~QMultiLineEdit @ 0039673c ==== */

/* non-virtual thunk to QMultiLineEdit::~QMultiLineEdit() */

void __thiscall QMultiLineEdit::~QMultiLineEdit(QMultiLineEdit *this)

{
                    /* WARNING: Could not recover jumptable at 0x00396758. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(PTR_LAB_00548744 + 0x71ac))(this + -0x24);
  return;
}


/* ==== QMultiLineEdit::~QMultiLineEdit @ 00396760 ==== */

/* non-virtual thunk to QMultiLineEdit::~QMultiLineEdit() */

void __thiscall QMultiLineEdit::~QMultiLineEdit(QMultiLineEdit *this)

{
                    /* WARNING: Could not recover jumptable at 0x0039677c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(PTR_LAB_00548744 + 0x73b0))(this + -0x24);
  return;
}


/* ==== QList<QMultiLineEdit::QMultiLineEditRow>::deleteItem @ 00396818 ==== */

/* QList<QMultiLineEdit::QMultiLineEditRow>::deleteItem(void*) */

void __thiscall
QList<QMultiLineEdit::QMultiLineEditRow>::deleteItem
          (QList<QMultiLineEdit::QMultiLineEditRow> *this,void *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  if ((this[4] == (QList<QMultiLineEdit::QMultiLineEditRow>)0x0) || (param_1 == (void *)0x0)) {
    return;
  }
  piVar4 = *(int **)param_1;
  iVar3 = *piVar4;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x0039689c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(param_1);
  return;
}

