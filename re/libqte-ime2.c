
/* ==== QLineEdit::received @ 000fbc28 ==== */

/* QLineEdit::received(QCString const&, QArray<char> const&) */

void __thiscall QLineEdit::received(QLineEdit *this,QCString *param_1,QArray *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  code *pcVar4;
  undefined1 auStack_20 [4];
  undefined4 *local_1c;
  
  iVar1 = (*(code *)PTR_receivers_00550260)(this,PTR_LAB_0054868c + 0x2730);
  if ((iVar1 == 0) || ((*(uint *)(this + 4) & 0x10) != 0)) {
    return;
  }
  (*(code *)PTR_QGListIterator_0054fc88)(auStack_20,iVar1);
  while ((local_1c != (undefined4 *)0x0 && (piVar3 = (int *)*local_1c, piVar3 != (int *)0x0))) {
    (*(code *)PTR_operator___0054d810)(auStack_20);
    iVar2 = *piVar3;
    iVar1 = piVar3[4];
    *(QLineEdit **)(iVar2 + 0x20) = this;
    if (iVar1 == 1) {
      pcVar4 = (code *)piVar3[1];
      iVar1 = piVar3[2] >> 1;
      if ((piVar3[2] & 1U) != 0) {
        pcVar4 = *(code **)(pcVar4 + *(int *)(iVar2 + iVar1));
      }
      (*pcVar4)(iVar2 + iVar1,param_1);
    }
    else if (iVar1 == 2) {
      pcVar4 = (code *)piVar3[1];
      iVar1 = piVar3[2] >> 1;
      if ((piVar3[2] & 1U) != 0) {
        pcVar4 = *(code **)(pcVar4 + *(int *)(iVar2 + iVar1));
      }
      (*pcVar4)(iVar2 + iVar1,param_1,param_2);
    }
    else if (iVar1 == 0) {
      pcVar4 = (code *)piVar3[1];
      iVar1 = piVar3[2] >> 1;
      if ((piVar3[2] & 1U) != 0) {
        pcVar4 = *(code **)(pcVar4 + *(int *)(iVar2 + iVar1));
      }
      (*pcVar4)(iVar2 + iVar1);
    }
  }
  (*(code *)PTR__QGListIterator_00548818)(auStack_20);
  return;
}


/* ==== QLineEdit::initMetaObject @ 001003f4 ==== */

/* QLineEdit::initMetaObject() */

void QLineEdit::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00549168 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_00548a28)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x1fd0), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)
              (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4194,puVar1 + 0x1fd0);
  }
                    /* WARNING: Could not recover jumptable at 0x00100480. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054e690)();
  return;
}


/* ==== QWSServer::sendIMEvent @ 0020dd84 ==== */

/* QWSServer::sendIMEvent(QWSServer::IMState, QString const&, int, int) */

void __thiscall
QWSServer::sendIMEvent
          (undefined4 param_1,undefined4 param_2,int *param_3,undefined4 param_4,undefined4 param_5)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c;
  undefined4 *local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  
  puVar2 = PTR_qwsServer_00550120;
  puVar1 = PTR_PTR_0054867c;
  puVar7 = *(undefined4 **)(PTR_PTR_0054867c + 0x3de8);
  local_54 = 0x14;
  local_58 = 0xf;
  local_48 = &local_3c;
  local_5c = PTR_vtable_0054fda8 + 8;
  local_50 = 0xffffffff;
  local_4c = 0;
  local_44 = 0;
  local_40 = 0;
  if (puVar7 == (undefined4 *)0x0) {
    puVar7 = *(undefined4 **)(*(int *)PTR_qwsServer_00550120 + 0x5c);
  }
  if (*(int *)(PTR_PTR_0054867c + -0x7c90) == 1) {
    puVar3 = *(undefined4 **)(PTR_PTR_0054867c + 0x3df0);
    if ((*(undefined4 **)(PTR_PTR_0054867c + 0x3df0) == (undefined4 *)0x0) &&
       (puVar3 = puVar7, puVar7 == (undefined4 *)0x0)) {
      local_3c = 0;
      goto LAB_0020de30;
    }
  }
  else {
    local_3c = 0;
    if (puVar7 == (undefined4 *)0x0) goto LAB_0020de30;
    puVar3 = puVar7;
  }
  local_3c = *puVar3;
  puVar7 = puVar3;
LAB_0020de30:
  local_30 = param_5;
  local_2c = *(int *)(*param_3 + 0xc);
  local_38 = param_2;
  local_34 = param_4;
  (*(code *)PTR_setData_00550c44)(&local_5c,*(undefined4 *)(*param_3 + 4),local_2c << 1,1);
  local_28 = local_44;
  local_60 = 0xffffffff;
  piVar4 = (int *)(*(code *)PTR_operator___0054a610)(*(int *)puVar2 + 0x34,&local_60);
  iVar6 = *piVar4;
  if (iVar6 != 0) {
    (*(code *)PTR_sendEvent_00551f80)(iVar6,&local_5c);
  }
  if (((puVar7 != (undefined4 *)0x0) && (iVar5 = puVar7[5], iVar5 != 0)) && (iVar6 != iVar5)) {
    (*(code *)PTR_sendEvent_00551f80)(iVar5,&local_5c);
  }
  puVar2 = PTR__QWSProtocolItem_0054d51c;
  local_5c = PTR_vtable_0054c048 + 8;
  *(undefined4 *)(puVar1 + -0x7c90) = param_2;
  *(undefined4 **)(puVar1 + 0x3df0) = puVar7;
  (*(code *)puVar2)(&local_5c);
  return;
}


/* ==== QWSServer::updateClientCursorPos @ 0020f274 ==== */

/* QWSServer::updateClientCursorPos() */

void __thiscall QWSServer::updateClientCursorPos(QWSServer *this)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)PTR_qwsServer_00550120 + 0x60);
  if ((iVar1 == 0) &&
     (iVar1 = (*(code *)PTR_windowAt_0054a08c)
                        (*(int *)PTR_qwsServer_00550120,PTR_mousePosition_00551364), iVar1 == 0)) {
    return;
  }
  if ((*(int *)(iVar1 + 0x14) == 0) ||
     (*(int *)(*(int *)(this + 0x54) + 0x18) == *(int *)(iVar1 + 0x14))) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0020f2e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_sendMouseEvent_00550fe8)
            (PTR_mousePosition_00551364,*(undefined4 *)(*(int *)(this + 0x54) + 0x1c));
  return;
}


/* ==== QLineEdit::getCurrentInputMethod @ 0033a04c ==== */

/* QLineEdit::getCurrentInputMethod() */

undefined2 __thiscall QLineEdit::getCurrentInputMethod(QLineEdit *this)

{
  return *(undefined2 *)(this + 0xc4);
}


/* ==== QLineEdit::setInputMethodEnable @ 0033a058 ==== */

/* QLineEdit::setInputMethodEnable(bool) */

void __thiscall QLineEdit::setInputMethodEnable(QLineEdit *this,bool param_1)

{
  this[0xc6] = (QLineEdit)param_1;
  return;
}


/* ==== QLineEdit::setDefInputMethods @ 0033a060 ==== */

/* QLineEdit::setDefInputMethods(unsigned short, unsigned short) */

void __thiscall QLineEdit::setDefInputMethods(QLineEdit *this,ushort param_1,ushort param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  (*(code *)PTR_printf_0054b63c)
            (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x422c,(uint)param_1,
             (uint)param_2);
  uVar3 = param_1 & 0x3fff;
  if (param_1 == 0) {
    uVar3 = 0x3fff;
  }
  *(ushort *)(this + 0xc2) = (ushort)uVar3;
  if ((param_2 != 0) && ((param_2 & 0x3fff) != 0)) {
    *(ushort *)(this + 0xc4) = param_2;
    return;
  }
  uVar2 = 0;
  uVar1 = uVar3;
  do {
    if ((uVar1 & 1) != 0) break;
    uVar2 = uVar2 + 1;
    uVar1 = (int)uVar3 >> (uVar2 & 0x1f);
  } while (uVar2 != 0x10);
  *(ushort *)(this + 0xc4) = (ushort)(1 << (uVar2 & 0x1f)) & (ushort)uVar3;
  return;
}


/* ==== QLineEdit::blinkSlot @ 0033a28c ==== */

/* QLineEdit::blinkSlot() */

void __thiscall QLineEdit::blinkSlot(QLineEdit *this)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = (*(code *)PTR_hasFocus_00550dd0)();
  if ((iVar1 == 0) && (this[0xb8] == (QLineEdit)0x0)) {
LAB_0033a2d8:
    iVar1 = (*(code *)PTR_hasFocus_00550dd0)(this);
  }
  else {
    iVar3 = *(int *)(this + 0xa0);
    iVar1 = *(int *)(iVar3 + 0x10);
    this[0xb8] = (QLineEdit)((byte)this[0xb8] ^ 1);
    if ((iVar1 != 0) && (*(char *)(iVar3 + 0x14) == '\0')) {
      iVar1 = *(int *)(iVar3 + 0x9c);
      if (iVar1 <= *(int *)(iVar3 + 0xa4)) {
        iVar2 = *(int *)(iVar3 + 0xa0);
        if (iVar2 <= *(int *)(iVar3 + 0xa8)) {
          (*(code *)PTR_repaint_00549944)
                    (this,iVar1,iVar2,(*(int *)(iVar3 + 0xa4) - iVar1) + 1,
                     (*(int *)(iVar3 + 0xa8) - iVar2) + 1,0);
          goto LAB_0033a2d8;
        }
      }
    }
    (*(code *)PTR_repaint_00549944)
              (this,0,0,(*(int *)(this + 0x54) - *(int *)(this + 0x4c)) + 1,
               (*(int *)(this + 0x58) - *(int *)(this + 0x50)) + 1,0);
    iVar1 = (*(code *)PTR_hasFocus_00550dd0)(this);
  }
  if (iVar1 == 0) {
    (*(code *)PTR_stop_005505ac)(*(int *)(this + 0xa0) + 0x18);
    iVar1 = *(int *)(this + 0xa4);
    if (*(int *)(this + 200) == iVar1) {
      return;
    }
  }
  else {
    iVar3 = *(int *)(this + 0xa0);
    iVar1 = (*(code *)PTR_cursorFlashTime_0054ed34)();
    (*(code *)PTR_start_0054e8d0)(iVar3 + 0x18,iVar1 / 2,1);
    iVar1 = *(int *)(this + 0xa4);
    if (*(int *)(this + 200) == iVar1) {
      return;
    }
  }
  *(int *)(this + 200) = iVar1;
                    /* WARNING: Could not recover jumptable at 0x0033a350. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_signalCursorPosChange_0054a3d0)(this);
  return;
}


/* ==== QLineEdit::focusOutEvent @ 0033b874 ==== */

/* QLineEdit::focusOutEvent(QFocusEvent*) */

void QLineEdit::focusOutEvent(QFocusEvent *param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  (*(code *)PTR_QCString_0054ab24)
            (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
  (*(code *)PTR_QCString_0054ab24)
            (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
  (*(code *)PTR_send_0054e530)(local_20,local_28);
  puVar3 = PTR_vtable_0054946c + 8;
  local_28[0] = puVar3;
  (*(code *)PTR__QGArray_0054a964)(local_28);
  local_20[0] = puVar3;
  (*(code *)PTR__QGArray_0054a964)(local_20);
  iVar1 = (*(code *)PTR_reason_0054e6f0)();
  if ((iVar1 != 2) && (iVar1 = (*(code *)PTR_reason_0054e6f0)(), iVar1 != 3)) {
    (*(code *)PTR_deselect_0054e3a4)(param_1);
  }
  (*(code *)PTR_stop_005505ac)(*(int *)(param_1 + 0xa0) + 0x44);
  if (param_1[0xb8] != (QFocusEvent)0x0) {
    (*(code *)PTR_blinkSlot_0054bba0)(param_1);
  }
  puVar3 = PTR_qt_lineedit_password_visible_on_focus_0054cc44;
  iVar1 = *(int *)(param_1 + 0xa0);
  *(undefined1 *)(iVar1 + 0x14) = 1;
  if ((*puVar3 != '\0') && (*(char *)(iVar1 + 0xd8) != '\0')) {
    iVar2 = *(int *)param_1;
    *(undefined1 *)(iVar1 + 0xd8) = 0;
    (**(code **)(iVar2 + 0x198))(param_1,2);
  }
  (*(code *)PTR_repaint_00549944)
            (param_1,0,0,(*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c)) + 1,
             (*(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50)) + 1,0);
  return;
}


/* ==== QLineEdit::init @ 0033c174 ==== */

/* QLineEdit::init() */

void __thiscall QLineEdit::init(QLineEdit *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  code *pcVar10;
  int *local_38 [2];
  undefined1 *local_30;
  
  puVar5 = (undefined1 *)(*(code *)PTR_operator_new_00549ef4)(0xdc);
  puVar3 = PTR_QTimer_0054de98;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  local_30 = puVar5 + 0x18;
  puVar5[0x14] = 1;
  *puVar5 = 1;
  *(undefined4 *)(puVar5 + 4) = 0;
  puVar5[8] = 0;
  *(undefined4 *)(puVar5 + 0xc) = 0;
  *(undefined4 *)(puVar5 + 0x10) = 0;
  (*(code *)puVar3)(local_30,this,puVar1 + -0x40e0);
  (*(code *)PTR_QTimer_0054de98)
            (puVar5 + 0x44,this,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x40c8);
  (*(code *)PTR_QTimer_0054de98)
            (puVar5 + 0x70,this,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x40b0);
  puVar1 = PTR_operator_new_00549ef4;
  *(undefined4 *)(puVar5 + 0xa4) = 0xffffffff;
  *(undefined4 *)(puVar5 + 0xa0) = 0;
  *(undefined4 *)(puVar5 + 0x9c) = 0;
  *(undefined4 *)(puVar5 + 0xa8) = 0xffffffff;
  puVar5[0xac] = 0;
  puVar5[0xad] = 0;
  puVar6 = (undefined4 *)(*(code *)puVar1)(0xc);
  puVar3 = PTR_shared_null_0054e894;
  puVar1 = PTR_operator_new_00549ef4;
  *puVar6 = 1;
  iVar7 = (*(code *)puVar1)(0x10);
  piVar9 = *(int **)puVar3;
  if (piVar9 == (int *)0x0) {
    piVar9 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar1 = PTR_operator_new_00549ef4;
  *piVar9 = *piVar9 + 1;
  puVar6[1] = iVar7;
  *(undefined4 *)(iVar7 + 0xc) = 0;
  *(int **)(iVar7 + 8) = piVar9;
  *(undefined4 **)(puVar5 + 0xb0) = puVar6;
  puVar6[2] = 0;
  *(int *)iVar7 = iVar7;
  *(int *)(iVar7 + 4) = iVar7;
  puVar6 = (undefined4 *)(*(code *)puVar1)(0xc);
  puVar1 = PTR_operator_new_00549ef4;
  *puVar6 = 1;
  iVar7 = (*(code *)puVar1)(0x10);
  piVar9 = *(int **)puVar3;
  if (piVar9 == (int *)0x0) {
    piVar9 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  iVar8 = *piVar9;
  *(int **)(iVar7 + 8) = piVar9;
  *piVar9 = iVar8 + 1;
  *(undefined4 *)(iVar7 + 0xc) = 0;
  puVar2 = PTR_UINT_005486a0;
  puVar6[2] = 0;
  puVar6[1] = iVar7;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  *(int *)iVar7 = iVar7;
  *(int *)(iVar7 + 4) = iVar7;
  puVar5[0xc6] = 0x2a;
  puVar5[0xc5] = 0;
  puVar4 = PTR_connect_00550130;
  *(undefined4 **)(puVar5 + 0xb4) = puVar6;
  *(undefined4 *)(puVar5 + 0xd0) = 0xffffffff;
  *(undefined1 **)(this + 0xa0) = puVar5;
  puVar5[0xb8] = 1;
  puVar5[0xb9] = 0;
  puVar5[0xba] = 0;
  puVar5[0xbb] = 0;
  *(undefined4 *)(puVar5 + 0xbc) = 0;
  *(undefined4 *)(puVar5 + 0xc0) = 0;
  puVar5[0xc4] = 0;
  *(undefined4 *)(puVar5 + 200) = 0xffffffff;
  *(undefined4 *)(puVar5 + 0xcc) = 0;
  *(undefined4 *)(puVar5 + 0xd4) = 0;
  puVar5[0xd8] = 0;
  (*(code *)puVar4)(local_30,puVar2 + -0xb34,this,puVar1 + -0x40a4);
  (*(code *)PTR_connect_00550130)
            (*(int *)(this + 0xa0) + 0x44,puVar2 + -0xb34,this,
             PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4094);
  puVar2 = PTR_fromLatin1_0054e274;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  *(undefined4 *)(this + 0xac) = 0x7fff;
  this[0xb8] = (QLineEdit)0x1;
  *(undefined4 *)(this + 0xa4) = 0;
  *(undefined4 *)(this + 0xa8) = 0;
  *(undefined4 *)(this + 0xb0) = 0;
  *(undefined4 *)(this + 0xb4) = 0;
  this[0xb9] = (QLineEdit)0x0;
  this[0xba] = (QLineEdit)0x0;
  (*(code *)puVar2)(local_38,puVar1 + -0x35d8,0xffffffff);
  (*(code *)PTR_operator__0054cdd4)(this + 0x9c,local_38);
  iVar7 = *local_38[0];
  *local_38[0] = iVar7 + -1;
  if (iVar7 + -1 == 0) {
    if (local_38[0] == *(int **)puVar3) {
      *(undefined4 *)puVar3 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (**(code **)(*(int *)this + 0x90))(this,3);
  (**(code **)(*(int *)this + 0x68))(this,*(undefined4 *)PTR_ibeamCursor_0054a16c);
  (**(code **)(*(int *)this + 0x4c))(this,0xb);
  (**(code **)(*(int *)this + 0x188))(this,1);
  pcVar10 = *(code **)(*(int *)this + 0xe8);
  *(undefined4 *)(this + 0xbc) = 1;
  (*pcVar10)(this,1);
  (*(code *)PTR_setSizePolicy_0054f9b8)(this,7);
  puVar3 = PTR_connect_00550130;
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  this[0xc6] = (QLineEdit)0x1;
  *(undefined2 *)(this + 0xc2) = 0x3fff;
  this[0xc0] = (QLineEdit)0x0;
  *(undefined2 *)(this + 0xc4) = 0;
  *(undefined4 *)(this + 200) = 0;
  (*(code *)puVar3)(this,puVar1 + -0x4080,this,puVar1 + -0x4064);
  return;
}


/* ==== QLineEdit::imComposeEvent @ 0033c6fc ==== */

/* QLineEdit::imComposeEvent(QIMEvent*) */

void __thiscall QLineEdit::imComposeEvent(QLineEdit *this,QIMEvent *param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  QLineEdit *pQVar5;
  int *local_20 [2];
  
  iVar2 = (*(code *)PTR_isReadOnly_0054be8c)();
  if (iVar2 == 0) {
    pQVar5 = this + 0x9c;
    (*(code *)PTR_QString_0054e1c4)(local_20,pQVar5);
    (*(code *)PTR_remove_0054e808)
              (local_20,*(undefined4 *)(*(int *)(this + 0xa0) + 200),
               *(undefined4 *)(*(int *)(this + 0xa0) + 0xcc));
    iVar2 = local_20[0][3];
    uVar3 = (*(code *)PTR_maxLength_0054f03c)(this);
    puVar1 = PTR_insert_0054bd4c;
    if (iVar2 + 1U < uVar3) {
      iVar2 = *(int *)(this + 0xa0);
      *(undefined4 *)(iVar2 + 0xcc) = *(undefined4 *)(*(int *)(param_1 + 0xc) + 0xc);
      (*(code *)puVar1)(local_20,*(undefined4 *)(iVar2 + 200),param_1 + 0xc);
      iVar4 = *(int *)(this + 0xa0);
      iVar2 = *(int *)(param_1 + 4);
      *(undefined4 *)(iVar4 + 0xd0) = *(undefined4 *)(param_1 + 0x10);
      if (iVar2 == 0x54) {
        *(undefined4 *)(iVar4 + 0xd4) = *(undefined4 *)(param_1 + 0x18);
      }
      else {
        *(undefined4 *)(iVar4 + 0xd4) = 0;
      }
      puVar1 = PTR_operator__0054cdd4;
      *(int *)(this + 0xa4) = *(int *)(iVar4 + 200) + *(int *)(param_1 + 0x10);
      (*(code *)puVar1)(pQVar5,local_20);
      puVar1 = PTR_blinkOn_0054dc10;
      iVar2 = *(int *)(this + 0xa0);
      *(undefined1 *)(iVar2 + 0xad) = 1;
      *(undefined1 *)(iVar2 + 0x14) = 1;
      (*(code *)puVar1)(this);
      param_1[0x14] = (QIMEvent)0x1;
      if ((*PTR_qt_lineedit_password_visible_on_focus_0054cc44 != '\0') &&
         (iVar2 = (*(code *)PTR_echoMode_0054ad6c)(this), iVar2 == 2)) {
        (**(code **)(*(int *)this + 0x198))(this,0);
        *(undefined1 *)(*(int *)(this + 0xa0) + 0xd8) = 1;
      }
      puVar1 = PTR_textChanged_0054cf20;
      this[0xc0] = (QLineEdit)0x1;
      (*(code *)puVar1)(this,pQVar5);
      iVar2 = *local_20[0] + -1;
      *local_20[0] = iVar2;
    }
    else {
      iVar2 = *local_20[0];
      param_1[0x14] = (QIMEvent)0x1;
      iVar2 = iVar2 + -1;
      *local_20[0] = iVar2;
    }
    if (iVar2 == 0) {
      if (local_20[0] == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
      return;
    }
  }
  return;
}


/* ==== QLineEdit::paintEvent @ 0033d864 ==== */

/* QLineEdit::paintEvent(QPaintEvent*) */

void __thiscall QLineEdit::paintEvent(QLineEdit *this,QPaintEvent *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  code *pcVar11;
  undefined1 auStack_2f8 [4];
  undefined1 auStack_2f4 [4];
  int *local_2f0;
  int *local_2ec;
  undefined1 auStack_2e8 [4];
  int *local_2e4;
  int *local_2e0;
  int *local_2dc;
  int *local_2d8;
  int *local_2d4;
  int *local_2d0;
  undefined *local_2cc [2];
  undefined *local_2c4 [2];
  undefined *local_2bc [2];
  int local_2b4;
  int local_2b0;
  undefined1 auStack_2ac [4];
  int local_2a8;
  int local_2a4;
  int local_2a0;
  undefined1 auStack_29c [4];
  int local_298;
  undefined *local_294 [2];
  undefined1 auStack_28c [12];
  undefined1 auStack_280 [12];
  undefined1 auStack_274 [28];
  undefined1 auStack_258 [264];
  undefined1 auStack_150 [264];
  int local_48;
  int local_44;
  int local_40;
  int **local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  int **local_30;
  int **local_2c;
  
  iVar6 = *(int *)(this + 0xa0);
  if (*(char *)(iVar6 + 0xad) != '\0') {
    (*(code *)PTR_updateOffset_0054c644)();
    iVar6 = *(int *)(this + 0xa0);
  }
  if ((*(int *)(iVar6 + 0x10) == 0) || (*(char *)(iVar6 + 0x14) != '\0')) {
    (*(code *)PTR_makePixmap_0054cae0)(this);
    iVar6 = *(int *)(this + 0xa0);
    piVar1 = *(int **)(iVar6 + 0x10);
    if ((piVar1[3] == 0) || (local_38 = auStack_150, *(int *)(piVar1[3] + 4) == 0)) {
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))();
        iVar6 = *(int *)(this + 0xa0);
      }
      *(undefined4 *)(iVar6 + 0x10) = 0;
      return;
    }
    (*(code *)PTR_QPainter_00548a0c)(local_38,piVar1,this);
    piVar1 = (int *)(*(code *)PTR_colorGroup_0054b080)(this);
    if ((*(uint *)(this + 0x38) & 2) == 0) {
      uVar2 = 9;
    }
    else {
      uVar2 = 10;
    }
    uVar2 = (*(code *)PTR_brush_0054add0)(piVar1,uVar2);
    local_34 = auStack_2e8;
    (*(code *)PTR_QBrush_00550834)(local_34,uVar2);
    (*(code *)PTR_QFont_0054a37c)(auStack_2f4,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_280,auStack_2f4);
    (*(code *)PTR__QFont_0054bc80)(auStack_2f4);
    iVar6 = (*(code *)PTR_minMark_0054cbb8)(this);
    iVar7 = (*(code *)PTR_maxMark_005487d0)(this);
    iVar8 = *(int *)(this + 0xa0);
    if ((0 < *(int *)(iVar8 + 0xcc)) && (0 < *(int *)(iVar8 + 0xd4))) {
      iVar6 = *(int *)(iVar8 + 200) + *(int *)(iVar8 + 0xd0);
      iVar7 = *(int *)(iVar8 + 0xd4) + iVar6;
    }
    (*(code *)PTR_fillRect_0054ea68)
              (local_38,0,0,(*(int *)(this + 0x54) - *(int *)(this + 0x4c)) + 1,
               (*(int *)(this + 0x58) - *(int *)(this + 0x50)) + 1,local_34);
    (*(code *)PTR_displayText_0054e8c0)(&local_2e4,this);
    local_30 = &local_2e0;
    (*(code *)PTR_mid_0054eb40)(local_30,&local_2e4,0,iVar6);
    local_2c = &local_2dc;
    (*(code *)PTR_mid_0054eb40)(local_2c,&local_2e4,iVar6,iVar7 - iVar6);
    local_3c = &local_2d8;
    (*(code *)PTR_mid_0054eb40)(local_3c,&local_2e4,iVar7,local_2e4[3]);
    iVar8 = *(int *)(*(int *)(*(int *)(*(int *)(this + 0xa0) + 0x10) + 0xc) + 8);
    iVar6 = (*(code *)PTR_height_00549848)(auStack_280);
    iVar7 = (*(code *)PTR_descent_0054d76c)(auStack_280);
    iVar7 = (iVar8 + iVar6) / 2 - iVar7;
    iVar8 = *(int *)(this + 0xa8) + 2;
    local_44 = (*(code *)PTR_width_0054c1e4)(auStack_280,local_30,0xffffffff);
    local_40 = iVar7 + -1;
    iVar6 = (*(code *)PTR_composeMode_00549d78)(this);
    if (iVar6 != 0) {
      (*(code *)PTR_mid_0054eb40)
                (&local_2d4,&local_2e4,0,*(undefined4 *)(*(int *)(this + 0xa0) + 200));
      (*(code *)PTR_mid_0054eb40)
                (&local_2d0,&local_2e4,*(undefined4 *)(*(int *)(this + 0xa0) + 200),
                 *(undefined4 *)(*(int *)(this + 0xa0) + 0xcc));
      iVar6 = (*(code *)PTR_width_0054c1e4)(auStack_280,&local_2d4,0xffffffff);
      iVar9 = (*(code *)PTR_width_0054c1e4)(auStack_280,&local_2d0,0xffffffff);
      if (*(int *)PTR_qt_im_compose_background_0054a360 == 0) {
        (*(code *)PTR_setPen_00550670)(local_38,*(int *)(*piVar1 + 0x18) + 8);
        iVar7 = iVar7 + 1;
        (*(code *)PTR_drawLine_0054bef8)(local_38,iVar8 + iVar6,iVar7,iVar9 + iVar8 + iVar6,iVar7);
      }
      else {
        (*(code *)PTR_fillRect_0054ea68)
                  (local_38,iVar8 + iVar6,0,iVar9,
                   (*(int *)(this + 0x58) - *(int *)(this + 0x50)) + 1,
                   *(int *)PTR_qt_im_compose_background_0054a360);
      }
      iVar6 = *local_2d0;
      *local_2d0 = iVar6 + -1;
      if (iVar6 + -1 == 0) {
        if (local_2d0 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar6 = *local_2d4;
      *local_2d4 = iVar6 + -1;
      if (iVar6 + -1 == 0) {
        if (local_2d4 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
    }
    iVar6 = local_44;
    if ((iVar8 < *(int *)(*(int *)(*(int *)(*(int *)(this + 0xa0) + 0x10) + 0xc) + 4)) &&
       (-1 < iVar8 + local_44)) {
      (*(code *)PTR_setPen_00550670)(local_38,*(int *)(*piVar1 + 0x18) + 8);
      (*(code *)PTR_drawText_005491b4)(local_38,iVar8,local_40,local_30,0xffffffff);
    }
    iVar8 = iVar8 + iVar6;
    iVar6 = (*(code *)PTR_width_0054c1e4)(auStack_280,local_2c,0xffffffff);
    iVar7 = iVar8 + iVar6;
    if ((iVar8 < *(int *)(*(int *)(*(int *)(*(int *)(this + 0xa0) + 0x10) + 0xc) + 4)) &&
       (-1 < iVar7)) {
      iVar9 = (*(code *)PTR_ascent_0054ee78)(auStack_280);
      iVar5 = (*(code *)PTR_height_00549848)(auStack_280);
      uVar2 = (*(code *)PTR_brush_0054add0)(piVar1,0xc);
      (*(code *)PTR_fillRect_0054ea68)(local_38,iVar8,(local_40 - iVar9) + -1,iVar6,iVar5 + 2,uVar2)
      ;
      (*(code *)PTR_setPen_00550670)(local_38,*(int *)(*piVar1 + 0x34) + 8);
      (*(code *)PTR_drawText_005491b4)(local_38,iVar8,local_40,local_2c,0xffffffff);
    }
    iVar6 = (*(code *)PTR_width_0054c1e4)(auStack_280,local_3c,0xffffffff);
    if ((iVar7 < *(int *)(*(int *)(*(int *)(*(int *)(this + 0xa0) + 0x10) + 0xc) + 4)) &&
       (-1 < iVar7 + iVar6)) {
      (*(code *)PTR_setPen_00550670)(local_38,*(int *)(*piVar1 + 0x18) + 8);
      (*(code *)PTR_drawText_005491b4)(local_38,iVar7,local_40,local_3c,0xffffffff);
    }
    (*(code *)PTR_setPen_00550670)(local_38,*(int *)(*piVar1 + 0x18) + 8);
    iVar8 = *(int *)(this + 0xa0);
    iVar6 = (*(code *)PTR_frameW_0054f314)(this);
    iVar7 = (*(code *)PTR_ascent_0054ee78)(auStack_280);
    puVar10 = PTR_height_00549848;
    *(int *)(iVar8 + 0xa0) = (local_40 + iVar6) - iVar7;
    iVar6 = *(int *)(this + 0xa0);
    uVar2 = (*(code *)puVar10)(auStack_280);
    (*(code *)PTR_setHeight_0054a8cc)(iVar6 + 0x9c,uVar2);
    iVar6 = *local_2d8;
    *(undefined1 *)(*(int *)(this + 0xa0) + 0x14) = 0;
    *local_2d8 = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2d8 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    iVar6 = *local_2dc;
    *local_2dc = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2dc == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    iVar6 = *local_2e0;
    *local_2e0 = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2e0 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    iVar6 = *local_2e4;
    *local_2e4 = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2e4 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_280);
    (*(code *)PTR__QBrush_0054b078)(local_34);
    (*(code *)PTR__QPainter_00551ed0)(local_38);
  }
  (*(code *)PTR_QPainter_0054fedc)(auStack_258,this + 0x24);
  iVar6 = (*(code *)PTR_frame_005492d8)(this);
  if (iVar6 == 0) {
    (*(code *)PTR_drawPixmap_0054eb0c)
              (auStack_258,0,0,*(undefined4 *)(*(int *)(this + 0xa0) + 0x10),0,0,0xffffffff,
               0xffffffff);
    iVar6 = (*(code *)PTR_hasFocus_00550dd0)(this);
  }
  else {
    piVar1 = (int *)(*(code *)PTR_style_0054c3f8)(this);
    iVar7 = *(int *)(this + 0x50);
    iVar8 = *(int *)(this + 0x58);
    iVar6 = *(int *)(this + 0x4c);
    iVar9 = *(int *)(this + 0x54);
    pcVar11 = *(code **)(*piVar1 + 0x78);
    uVar2 = (*(code *)PTR_colorGroup_0054b080)(this);
    piVar3 = (int *)(*(code *)PTR_style_0054c3f8)(this);
    uVar4 = (**(code **)(*piVar3 + 0xbc))(piVar3);
    (*pcVar11)(piVar1,auStack_258,0,0,(iVar9 - iVar6) + 1,(iVar8 - iVar7) + 1,uVar2,1,uVar4,0);
    uVar2 = (*(code *)PTR_frameW_0054f314)(this);
    uVar4 = (*(code *)PTR_frameW_0054f314)(this);
    (*(code *)PTR_drawPixmap_0054eb0c)
              (auStack_258,uVar2,uVar4,*(undefined4 *)(*(int *)(this + 0xa0) + 0x10),0,0,0xffffffff,
               0xffffffff);
    iVar6 = (*(code *)PTR_hasFocus_00550dd0)(this);
  }
  if (iVar6 == 0) {
    iVar6 = *(int *)(this + 0xa0);
    if (*(int **)(iVar6 + 0x10) != (int *)0x0) {
      (**(code **)(**(int **)(iVar6 + 0x10) + 4))();
      iVar6 = *(int *)(this + 0xa0);
    }
    *(undefined4 *)(iVar6 + 0x10) = 0;
  }
  else {
    iVar9 = *(int *)(this + 0xa8);
    iVar6 = (*(code *)PTR_frameW_0054f314)(this);
    (*(code *)PTR_QFont_0054a37c)(auStack_2f8,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_28c,auStack_2f8);
    (*(code *)PTR__QFont_0054bc80)(auStack_2f8);
    (*(code *)PTR_displayText_0054e8c0)(&local_2f0,this);
    (*(code *)PTR_left_0054d518)(&local_2ec,&local_2f0,*(undefined4 *)(this + 0xa4));
    iVar7 = (*(code *)PTR_width_0054c1e4)(auStack_28c,&local_2ec,0xffffffff);
    iVar8 = *(int *)(this + 0xa0);
    iVar7 = iVar9 + iVar6 + iVar7;
    *(int *)(iVar8 + 0x9c) = iVar7;
    *(int *)(iVar8 + 0xa8) =
         *(int *)(iVar8 + 0xa0) + (*(int *)(iVar8 + 0xa8) - *(int *)(iVar8 + 0xa0));
    *(int *)(iVar8 + 0xa4) = iVar7 + 4;
    iVar6 = *local_2ec;
    *local_2ec = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2ec == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_2ec);
    }
    iVar6 = *local_2f0;
    *local_2f0 = iVar6 + -1;
    if (iVar6 + -1 == 0) {
      if (local_2f0 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_28c);
    iVar7 = *(int *)(this + 0xa0);
    iVar6 = *(int *)(iVar7 + 0x9c);
    iVar8 = iVar6 + 2;
    local_48 = *(int *)(iVar7 + 0xa8);
    iVar9 = *(int *)(iVar7 + 0xa0);
    if (((*(char *)(iVar7 + 8) == '\0') && (this[0xb8] != (QLineEdit)0x0)) &&
       (iVar7 = (*(code *)PTR_intersects_0054c9a4)(iVar7 + 0x9c,param_1 + 0xc), iVar7 != 0)) {
      piVar1 = (int *)(*(code *)PTR_colorGroup_0054b080)(this);
      (*(code *)PTR_setPen_00550670)(auStack_258,*(int *)(*piVar1 + 0x18) + 8);
      local_2b4 = iVar8;
      local_2b0 = iVar9;
      (*(code *)PTR_mapToGlobal_0054aec8)(auStack_2ac,this,&local_2b4);
      local_2a0 = local_48;
      local_2a4 = iVar8;
      (*(code *)PTR_mapToGlobal_0054aec8)(auStack_29c,this,&local_2a4);
      puVar10 = PTR_QGArray_0054a59c;
      if ((local_2a8 != *(int *)PTR_CursorLastTopY_00549070) ||
         (local_298 != *(int *)PTR_CursorLastBotY_0055090c)) {
        *(int *)PTR_CursorLastTopY_00549070 = local_2a8;
        *(int *)PTR_CursorLastBotY_0055090c = local_298;
        (*(code *)puVar10)(local_294);
        puVar10 = PTR_vtable_0054946c + 8;
        local_294[0] = puVar10;
        (*(code *)PTR_QGArray_0054f5a8)(local_2cc,local_294);
        local_2cc[0] = puVar10;
        (*(code *)PTR_QDataStream_0054f22c)(auStack_274,local_2cc,2);
        local_2cc[0] = puVar10;
        (*(code *)PTR__QGArray_0054a964)(local_2cc);
        uVar2 = (*(code *)PTR_operator<<_0054d628)
                          (auStack_274,*(undefined4 *)PTR_CursorLastTopY_00549070);
        (*(code *)PTR_operator<<_0054d628)(uVar2,*(undefined4 *)PTR_CursorLastBotY_0055090c);
        (*(code *)PTR_QCString_0054ab24)
                  (local_2c4,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
        (*(code *)PTR_QCString_0054ab24)
                  (local_2bc,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4014);
        (*(code *)PTR_send_0054c12c)(local_2c4,local_2bc,local_294);
        local_2bc[0] = puVar10;
        (*(code *)PTR__QGArray_0054a964)(local_2bc);
        local_2c4[0] = puVar10;
        (*(code *)PTR__QGArray_0054a964)(local_2c4);
        (*(code *)PTR_qDebug_00548b00)
                  (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3ff8,
                   *(undefined4 *)PTR_CursorLastTopY_00549070,
                   *(undefined4 *)PTR_CursorLastBotY_0055090c);
        (*(code *)PTR__QDataStream_0054e60c)(auStack_274);
        local_294[0] = puVar10;
        (*(code *)PTR__QGArray_0054a964)(local_294);
      }
      (*(code *)PTR_drawLine_0054bef8)(auStack_258,iVar8,iVar9,iVar8,local_48);
      iVar7 = (*(code *)PTR_style_0054c3f8)(this);
      if (*(int *)(iVar7 + 0x24) != 1) {
        (*(code *)PTR_drawLine_0054bef8)(auStack_258,iVar6,iVar9,iVar6 + 4,iVar9);
        (*(code *)PTR_drawLine_0054bef8)(auStack_258,iVar6,local_48,iVar6 + 4,local_48);
      }
    }
    if (PTR_PTR_0054867c[0x4a92] != '\0') {
      (**(code **)(*(int *)this + 0x18c))(this,iVar8,iVar9,1,(local_48 - iVar9) + 1,1);
    }
  }
  (*(code *)PTR__QPainter_00551ed0)(auStack_258);
  return;
}


/* ==== QLineEdit::validateAndSet @ 0033f1d0 ==== */

/* QLineEdit::validateAndSet(QString const&, int, int, int) */

undefined4 __thiscall
QLineEdit::validateAndSet(QLineEdit *this,QString *param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined *puVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  QLineEdit *pQVar13;
  int local_res8 [2];
  undefined1 auStack_60 [4];
  undefined1 auStack_5c [4];
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  undefined1 auStack_48 [12];
  undefined1 auStack_3c [12];
  int local_30;
  int **local_2c;
  
  uVar9 = *(uint *)(*(int *)param_1 + 0xc);
  local_res8[0] = param_2;
  uVar3 = (*(code *)PTR_maxLength_0054f03c)();
  if (uVar3 < uVar9) {
    return 0;
  }
  (*(code *)PTR_forceIMEnd_0054e508)(this);
  local_2c = &local_4c;
  (*(code *)PTR_QString_0054e1c4)(local_2c,param_1);
  uVar3 = local_4c[3];
  uVar9 = 0;
  if (uVar3 != 0) {
    iVar11 = 0;
    piVar5 = local_4c;
    while( true ) {
      if (uVar3 <= uVar9) {
        pcVar6 = PTR_null_00550c74;
      }
      else {
        pcVar6 = (char *)(iVar11 + piVar5[1]);
      }
      if (((byte)pcVar6[1] < 0x20) && (*pcVar6 == '\0')) {
        if ((*piVar5 != 1) || (uVar3 <= uVar9)) {
          (*(code *)PTR_subat_0054b338)(local_2c,uVar9);
          piVar5 = local_4c;
        }
        iVar7 = piVar5[1];
        piVar5[4] = piVar5[4] | 0x40000000;
        ((undefined1 *)(iVar11 + iVar7))[1] = 0x20;
        *(undefined1 *)(iVar11 + iVar7) = 0;
        piVar5 = local_4c;
      }
      uVar9 = uVar9 + 1;
      iVar11 = iVar11 + 2;
      if ((uint)piVar5[3] <= uVar9) break;
      uVar3 = piVar5[3];
    }
  }
  uVar4 = (*(code *)PTR_maxLength_0054f03c)(this);
  (*(code *)PTR_truncate_00549dd0)(local_2c,uVar4);
  piVar5 = (int *)(*(code *)PTR_validator_005509c8)(this);
  if (piVar5 != (int *)0x0) {
    iVar11 = (**(code **)(*piVar5 + 0x3c))(piVar5,local_2c,local_res8);
    if ((iVar11 == 0) &&
       (iVar11 = (**(code **)(*piVar5 + 0x3c))(piVar5,this + 0x9c,this + 0xa4), iVar11 != 0)) {
      uVar4 = 0;
      goto LAB_0033f71c;
    }
  }
  pQVar13 = this + 0x9c;
  local_30 = (*(code *)PTR_operator___00550d94)(local_2c,pQVar13);
  if ((*(int *)(this + 0xb4) == param_4) && (param_3 == *(int *)(this + 0xb0))) {
    iVar11 = *(int *)(this + 0xa4);
    if ((iVar11 != local_res8[0]) || (local_30 != 0)) goto LAB_0033f414;
  }
  else {
    iVar11 = *(int *)(this + 0xa4);
LAB_0033f414:
    iVar7 = (*(code *)PTR_minMark_0054cbb8)(this);
    if (iVar11 < iVar7) {
      uVar9 = *(uint *)(this + 0xa4);
      uVar3 = uVar9;
    }
    else {
      uVar3 = (*(code *)PTR_minMark_0054cbb8)(this);
      uVar9 = *(uint *)(this + 0xa4);
    }
    iVar7 = (*(code *)PTR_maxMark_005487d0)(this);
    iVar11 = local_res8[0];
    puVar2 = PTR_minMark_0054cbb8;
    if (iVar7 < (int)uVar9) {
      iVar12 = *(int *)(this + 0xa4);
      *(int *)(this + 0xb0) = param_3;
      *(int *)(this + 0xb4) = param_4;
      *(int *)(this + 0xa4) = local_res8[0];
      iVar7 = (*(code *)puVar2)(this);
      if (iVar7 <= iVar11) goto LAB_0033f8c8;
LAB_0033f490:
      uVar10 = *(uint *)(this + 0xa4);
      uVar9 = uVar10;
    }
    else {
      iVar12 = (*(code *)PTR_maxMark_005487d0)(this);
      iVar11 = local_res8[0];
      puVar2 = PTR_minMark_0054cbb8;
      *(int *)(this + 0xb0) = param_3;
      *(int *)(this + 0xb4) = param_4;
      *(int *)(this + 0xa4) = local_res8[0];
      iVar7 = (*(code *)puVar2)(this);
      if (iVar11 < iVar7) goto LAB_0033f490;
LAB_0033f8c8:
      uVar9 = (*(code *)PTR_minMark_0054cbb8)(this);
      uVar10 = *(uint *)(this + 0xa4);
    }
    if ((int)uVar9 <= (int)uVar3) {
      iVar11 = (*(code *)PTR_minMark_0054cbb8)(this);
      if ((int)uVar10 < iVar11) {
        uVar10 = *(uint *)(this + 0xa4);
        uVar3 = uVar10;
      }
      else {
        uVar3 = (*(code *)PTR_minMark_0054cbb8)(this);
        uVar10 = *(uint *)(this + 0xa4);
      }
    }
    iVar11 = 0;
    if ((int)uVar3 < 1) {
      uVar9 = 0;
    }
    else {
      uVar9 = 0;
      do {
        pcVar6 = PTR_null_00550c74;
        if (uVar9 < (uint)local_4c[3]) {
          pcVar6 = (char *)(iVar11 + local_4c[1]);
        }
        pcVar8 = PTR_null_00550c74;
        if (uVar9 < *(uint *)(*(int *)pQVar13 + 0xc)) {
          pcVar8 = (char *)(iVar11 + *(int *)(*(int *)pQVar13 + 4));
        }
        iVar11 = iVar11 + 2;
      } while (((pcVar8[1] == pcVar6[1]) && (*pcVar6 == *pcVar8)) &&
              (uVar9 = uVar9 + 1, uVar3 != uVar9));
    }
    iVar11 = (*(code *)PTR_maxMark_005487d0)(this);
    if (iVar11 < (int)uVar10) {
      iVar11 = *(int *)(this + 0xa4);
    }
    else {
      iVar11 = (*(code *)PTR_maxMark_005487d0)(this);
    }
    if (iVar12 <= iVar11) {
      iVar7 = *(int *)(this + 0xa4);
      iVar11 = (*(code *)PTR_maxMark_005487d0)(this);
      if (iVar11 < iVar7) {
        iVar12 = *(int *)(this + 0xa4);
      }
      else {
        iVar12 = (*(code *)PTR_maxMark_005487d0)(this);
      }
    }
    (*(code *)PTR_QFont_0054a37c)(auStack_5c,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_3c,auStack_5c);
    (*(code *)PTR__QFont_0054bc80)(auStack_5c);
    iVar11 = (*(code *)PTR_width_0054c1e4)(auStack_3c,local_2c,0xffffffff);
    (*(code *)PTR_QFont_0054a37c)(auStack_60,this + 0x68);
    (*(code *)PTR_QFontMetrics_00550b7c)(auStack_48,auStack_60);
    (*(code *)PTR__QFont_0054bc80)(auStack_60);
    iVar7 = (*(code *)PTR_width_0054c1e4)(auStack_48,pQVar13,0xffffffff);
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_48);
    (*(code *)PTR__QFontMetrics_0054e714)(auStack_3c);
    if (iVar11 < iVar7) {
      iVar12 = local_4c[3];
    }
    (*(code *)PTR_operator__0054cdd4)(pQVar13,local_2c);
    iVar11 = *(int *)(this + 0xa4);
    (*(code *)PTR_text_0054a620)(&local_50,this);
    bVar1 = false;
    if (iVar11 < local_50[3]) {
      (*(code *)PTR_text_0054a620)(&local_54,this);
      iVar11 = *local_54;
      bVar1 = iVar12 < local_54[3];
      *local_54 = iVar11 + -1;
      if (iVar11 + -1 == 0) {
        if (*(int **)PTR_shared_null_0054e894 == local_54) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
    }
    iVar11 = *local_50;
    *local_50 = iVar11 + -1;
    if (iVar11 + -1 == 0) {
      if (local_50 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_50);
    }
    if (bVar1) {
      (*(code *)PTR_text_0054a620)(&local_58,this);
      iVar11 = *local_58;
      iVar12 = local_58[3];
      *local_58 = iVar11 + -1;
      if (iVar11 + -1 == 0) {
        if (*(int **)PTR_shared_null_0054e894 == local_58) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
    }
    (*(code *)PTR_repaintArea_00551628)(this,uVar9,iVar12);
    puVar2 = PTR_textChanged_0054cf20;
    if (local_30 != 0) {
      this[0xc0] = (QLineEdit)0x1;
      (*(code *)puVar2)(this,pQVar13);
      uVar4 = 1;
      goto LAB_0033f71c;
    }
  }
  uVar4 = 1;
LAB_0033f71c:
  iVar11 = *local_4c;
  *local_4c = iVar11 + -1;
  if (iVar11 + -1 != 0) {
    return uVar4;
  }
  if (local_4c == *(int **)PTR_shared_null_0054e894) {
    *(undefined4 *)PTR_shared_null_0054e894 = 0;
  }
  (*(code *)PTR_deleteSelf_0054db6c)();
  return uVar4;
}


/* ==== QLineEdit::setText @ 00340ae4 ==== */

/* QLineEdit::setText(QString const&) */

void __thiscall QLineEdit::setText(QLineEdit *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int *piVar9;
  int *piVar10;
  QLineEdit *pQVar11;
  int *local_28 [2];
  
  (*(code *)PTR_forceIMEnd_0054e508)();
  pQVar11 = this + 0x9c;
  (*(code *)PTR_QString_0054e1c4)(local_28,pQVar11);
  (*(code *)PTR_operator__0054cdd4)(pQVar11,param_1);
  if (*(int *)(this + 0xac) < *(int *)(*(int *)(this + 0x9c) + 0xc)) {
    (*(code *)PTR_truncate_00549dd0)(pQVar11);
  }
  puVar1 = PTR_end_0054c924;
  *(undefined4 *)(this + 0xa8) = 0;
  *(undefined4 *)(this + 0xa4) = 0;
  *(undefined4 *)(this + 0xb0) = 0;
  *(undefined4 *)(this + 0xb4) = 0;
  (*(code *)puVar1)(this,0);
  iVar3 = (*(code *)PTR_validator_005509c8)(this);
  if (iVar3 != 0) {
    piVar4 = (int *)(*(code *)PTR_validator_005509c8)(this);
    (**(code **)(*piVar4 + 0x3c))(piVar4,pQVar11,this + 0xa4);
  }
  puVar1 = PTR_update_00549a2c;
  *(undefined1 *)(*(int *)(this + 0xa0) + 0x14) = 1;
  (*(code *)puVar1)(this);
  puVar1 = PTR_operator_new_00549ef4;
  iVar3 = *(int *)(this + 0xa0);
  if (*(char *)(iVar3 + 0xb8) != '\0') {
    piVar4 = *(int **)(iVar3 + 0xb0);
    if (*piVar4 == 1) {
      piVar4[2] = 0;
      piVar9 = *(int **)piVar4[1];
      piVar8 = piVar9;
      if ((int *)piVar4[1] != piVar9) {
        do {
          puVar2 = PTR_shared_null_0054e894;
          puVar1 = PTR_deleteSelf_0054db6c;
          piVar10 = (int *)piVar8[2];
          iVar3 = *piVar10;
          *piVar10 = iVar3 + -1;
          piVar9 = (int *)*piVar8;
          if (iVar3 + -1 == 0) {
            if (piVar10 == *(int **)puVar2) {
              *(undefined4 *)puVar2 = 0;
            }
            (*(code *)puVar1)(piVar10);
          }
          (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
          piVar8 = piVar9;
        } while ((int *)piVar4[1] != piVar9);
        iVar3 = *(int *)(this + 0xa0);
      }
      piVar4 = *(int **)(iVar3 + 0xb4);
      *piVar9 = (int)piVar9;
      iVar7 = *piVar4;
      *(int **)((int)piVar9 + 4) = piVar9;
    }
    else {
      *piVar4 = *piVar4 + -1;
      puVar5 = (undefined4 *)(*(code *)puVar1)(0xc);
      puVar1 = PTR_operator_new_00549ef4;
      *puVar5 = 1;
      iVar6 = (*(code *)puVar1)(0x10);
      piVar8 = *(int **)PTR_shared_null_0054e894;
      if (piVar8 == (int *)0x0) {
        piVar8 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      }
      iVar7 = *piVar8;
      *(undefined4 **)(iVar3 + 0xb0) = puVar5;
      iVar3 = *(int *)(this + 0xa0);
      *piVar8 = iVar7 + 1;
      *(undefined4 *)(iVar6 + 0xc) = 0;
      piVar4 = *(int **)(iVar3 + 0xb4);
      puVar5[1] = iVar6;
      iVar7 = *piVar4;
      *(int *)iVar6 = iVar6;
      *(int **)(iVar6 + 8) = piVar8;
      *(int *)(iVar6 + 4) = iVar6;
      puVar5[2] = 0;
    }
    puVar1 = PTR_operator_new_00549ef4;
    if (iVar7 == 1) {
      piVar4[2] = 0;
      piVar8 = *(int **)piVar4[1];
      if ((int *)piVar4[1] == piVar8) {
        *piVar8 = (int)piVar8;
        piVar8[1] = (int)piVar8;
      }
      else {
        do {
          puVar2 = PTR_shared_null_0054e894;
          puVar1 = PTR_deleteSelf_0054db6c;
          piVar9 = (int *)piVar8[2];
          iVar3 = *piVar9;
          *piVar9 = iVar3 + -1;
          piVar10 = (int *)*piVar8;
          if (iVar3 + -1 == 0) {
            if (piVar9 == *(int **)puVar2) {
              *(undefined4 *)puVar2 = 0;
            }
            (*(code *)puVar1)(piVar9);
          }
          (*(code *)PTR_operator_delete_0054f0c8)(piVar8);
          piVar8 = piVar10;
        } while ((int *)piVar4[1] != piVar10);
        iVar3 = *(int *)(this + 0xa0);
        *piVar10 = (int)piVar10;
        piVar10[1] = (int)piVar10;
      }
      *(undefined1 *)(iVar3 + 0xb9) = 1;
    }
    else {
      *piVar4 = iVar7 + -1;
      puVar5 = (undefined4 *)(*(code *)puVar1)(0xc);
      puVar1 = PTR_operator_new_00549ef4;
      *puVar5 = 1;
      iVar7 = (*(code *)puVar1)(0x10);
      piVar4 = *(int **)PTR_shared_null_0054e894;
      if (piVar4 == (int *)0x0) {
        piVar4 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      }
      iVar6 = *piVar4;
      *(undefined4 **)(iVar3 + 0xb4) = puVar5;
      iVar3 = *(int *)(this + 0xa0);
      *piVar4 = iVar6 + 1;
      puVar5[1] = iVar7;
      *(undefined4 *)(iVar7 + 0xc) = 0;
      *(int *)iVar7 = iVar7;
      *(int **)(iVar7 + 8) = piVar4;
      *(int *)(iVar7 + 4) = iVar7;
      puVar5[2] = 0;
      *(undefined1 *)(iVar3 + 0xb9) = 1;
    }
  }
  iVar3 = (*(code *)PTR_operator___00550d94)(local_28,pQVar11);
  if (iVar3 != 0) {
    (*(code *)PTR_textChanged_0054cf20)(this,pQVar11);
  }
  iVar3 = *local_28[0];
  *local_28[0] = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (local_28[0] == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return;
}


/* ==== QLineEdit::mousePressEvent @ 003448f4 ==== */

/* QLineEdit::mousePressEvent(QMouseEvent*) */

void __thiscall QLineEdit::mousePressEvent(QLineEdit *this,QMouseEvent *param_1)

{
  ushort uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined *local_74 [2];
  undefined *local_6c [2];
  undefined *local_64 [2];
  undefined *local_5c [2];
  undefined1 auStack_54 [28];
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  iVar2 = (*(code *)PTR_isReadOnly_0054be8c)();
  if ((iVar2 == 0) && (this[0xc6] != (QLineEdit)0x0)) {
    (*(code *)PTR_QGArray_0054a59c)(local_5c);
    puVar10 = PTR_vtable_0054946c + 8;
    local_5c[0] = puVar10;
    (*(code *)PTR_QGArray_0054f5a8)(local_64,local_5c);
    local_64[0] = puVar10;
    (*(code *)PTR_QDataStream_0054f22c)(auStack_54,local_64,2);
    local_64[0] = puVar10;
    (*(code *)PTR__QGArray_0054a964)(local_64);
    (*(code *)PTR_operator<<_0054e058)(auStack_54,(int)*(short *)(this + 0xc4));
    (*(code *)PTR_QCString_0054ab24)
              (local_6c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_74,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f9c);
    (*(code *)PTR_send_0054c12c)(local_6c,local_74,local_5c);
    local_74[0] = puVar10;
    (*(code *)PTR__QGArray_0054a964)(local_74);
    local_6c[0] = puVar10;
    (*(code *)PTR__QGArray_0054a964)(local_6c);
    (*(code *)PTR__QDataStream_0054e60c)(auStack_54);
    local_5c[0] = puVar10;
    (*(code *)PTR__QGArray_0054a964)(local_5c);
  }
  iVar2 = (*(code *)PTR_composeMode_00549d78)(this);
  if (iVar2 == 0) {
    iVar8 = *(int *)(this + 0xa0);
    uVar5 = *(undefined4 *)(param_1 + 0x10);
    *(undefined4 *)(iVar8 + 0xbc) = *(undefined4 *)(param_1 + 0xc);
    *(undefined4 *)(iVar8 + 0xc0) = uVar5;
    iVar2 = *(int *)(param_1 + 0x1c);
    *(undefined1 *)(iVar8 + 0xc4) = 0;
    puVar10 = PTR_xPosToCursorPos_0054f7a8;
    if (iVar2 == 2) {
      uVar5 = (*(code *)PTR_operator_new_00549ef4)(0xf4);
      (*(code *)PTR_QPopupMenu_0054bb10)(uVar5,this,0);
      piVar3 = (int *)(*(code *)PTR_operator_new_00549ef4)(0x2c);
      (*(code *)PTR_QGuardedPtrPrivate_00549958)(piVar3,uVar5);
      iVar2 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_78,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f7c);
      local_38 = (*(code *)PTR_insertItem_0054e8a8)(iVar2 + 0xbc,&local_78,0xffffffff,0xffffffff);
      iVar2 = *local_78;
      *local_78 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (local_78 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar2 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_7c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f74);
      local_34 = (*(code *)PTR_insertItem_0054e8a8)(iVar2 + 0xbc,&local_7c,0xffffffff,0xffffffff);
      iVar2 = *local_7c;
      *local_7c = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (local_7c == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_insertSeparator_00551524)(piVar3[10] + 0xbc,0xffffffff);
      iVar2 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_80,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f6c);
      local_30 = (*(code *)PTR_insertItem_0054e8a8)(iVar2 + 0xbc,&local_80,0xffffffff,0xffffffff);
      iVar2 = *local_80;
      *local_80 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (local_80 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar2 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_84,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f68);
      local_2c = (*(code *)PTR_insertItem_0054e8a8)(iVar2 + 0xbc,&local_84,0xffffffff,0xffffffff);
      iVar2 = *local_84;
      *local_84 = iVar2 + -1;
      if (iVar2 + -1 == 0) {
        if (local_84 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar2 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_88,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f60);
      iVar2 = (*(code *)PTR_insertItem_0054e8a8)(iVar2 + 0xbc,&local_88,0xffffffff,0xffffffff);
      iVar8 = *local_88;
      *local_88 = iVar8 + -1;
      if (iVar8 + -1 == 0) {
        if (local_88 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar8 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_8c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f58);
      iVar8 = (*(code *)PTR_insertItem_0054e8a8)(iVar8 + 0xbc,&local_8c,0xffffffff,0xffffffff);
      iVar9 = *local_8c;
      *local_8c = iVar9 + -1;
      if (iVar9 + -1 == 0) {
        if (local_8c == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_insertSeparator_00551524)(piVar3[10] + 0xbc,0xffffffff);
      iVar9 = piVar3[10];
      (*(code *)PTR_tr_0054c47c)
                (&local_90,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f50);
      iVar9 = (*(code *)PTR_insertItem_0054e8a8)(iVar9 + 0xbc,&local_90,0xffffffff,0xffffffff);
      iVar4 = *local_90;
      *local_90 = iVar4 + -1;
      if (iVar4 + -1 == 0) {
        if (local_90 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      if (*(char *)(*(int *)(this + 0xa0) + 8) == '\0') {
        bVar7 = *(int *)(*(int *)(*(int *)(this + 0xa0) + 0xb0) + 8) != 0;
      }
      else {
        bVar7 = false;
      }
      (*(code *)PTR_setItemEnabled_0055118c)(piVar3[10] + 0xbc,local_38,bVar7);
      if (*(char *)(*(int *)(this + 0xa0) + 8) == '\0') {
        bVar7 = *(int *)(*(int *)(*(int *)(this + 0xa0) + 0xb4) + 8) != 0;
      }
      else {
        bVar7 = false;
      }
      (*(code *)PTR_setItemEnabled_0055118c)(piVar3[10] + 0xbc,local_34,bVar7);
      iVar4 = piVar3[10];
      if ((*(char *)(*(int *)(this + 0xa0) + 8) == '\0') &&
         (iVar6 = (*(code *)PTR_hasMarkedText_0054fb9c)(this), iVar6 != 0)) {
        uVar5 = 1;
      }
      else {
        uVar5 = 0;
      }
      (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,local_30,uVar5);
      iVar4 = piVar3[10];
      uVar5 = (*(code *)PTR_hasMarkedText_0054fb9c)(this);
      (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,local_2c,uVar5);
      iVar4 = piVar3[10];
      if (*(char *)(*(int *)(this + 0xa0) + 8) == '\0') {
        uVar5 = (*(code *)PTR_clipboard_0054bb2c)();
        (*(code *)PTR_text_00550d18)(&local_94,uVar5);
        (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,iVar2,local_94[3] != 0);
        iVar4 = *local_94;
        *local_94 = iVar4 + -1;
        if (iVar4 + -1 == 0) {
          if (*(int **)PTR_shared_null_0054e894 == local_94) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)(local_94);
        }
      }
      else {
        (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,iVar2,0);
      }
      iVar4 = piVar3[10];
      if (*(char *)(*(int *)(this + 0xa0) + 8) == '\0') {
        (*(code *)PTR_text_0054a620)(&local_98,this);
        (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,iVar8,local_98[3] != 0);
        iVar4 = *local_98;
        *local_98 = iVar4 + -1;
        if (iVar4 + -1 == 0) {
          if (*(int **)PTR_shared_null_0054e894 == local_98) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)(local_98);
        }
      }
      else {
        (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,iVar8,0);
      }
      iVar4 = (*(code *)PTR_minMark_0054cbb8)(this);
      bVar7 = false;
      if (iVar4 == 0) {
        iVar4 = (*(code *)PTR_maxMark_005487d0)(this);
        (*(code *)PTR_text_0054a620)(&local_9c,this);
        iVar6 = *local_9c;
        bVar7 = local_9c[3] == iVar4;
        *local_9c = iVar6 + -1;
        if (iVar6 + -1 == 0) {
          if (*(int **)PTR_shared_null_0054e894 == local_9c) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
      }
      iVar4 = piVar3[10];
      (*(code *)PTR_text_0054a620)(&local_a0,this);
      (*(code *)PTR_setItemEnabled_0055118c)(iVar4 + 0xbc,iVar9,local_a0[3] != 0 && !bVar7);
      iVar4 = *local_a0;
      *local_a0 = iVar4 + -1;
      if (iVar4 + -1 == 0) {
        if (*(int **)PTR_shared_null_0054e894 == local_a0) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)(local_a0);
      }
      iVar4 = (*(code *)PTR_exec_0054f344)(piVar3[10],param_1 + 0x14,0);
      if ((int *)piVar3[10] != (int *)0x0) {
        (**(code **)(*(int *)piVar3[10] + 4))();
      }
      if (local_38 == iVar4) {
        (*(code *)PTR_undoInternal_0054a818)(this);
      }
      else if (local_34 == iVar4) {
        (*(code *)PTR_redoInternal_00551184)(this);
      }
      else if (local_30 == iVar4) {
        (*(code *)PTR_cut_00548fa0)(this);
      }
      else if (local_2c == iVar4) {
        (*(code *)PTR_copy_00551c58)(this);
      }
      else if (iVar2 == iVar4) {
        (*(code *)PTR_paste_005511a8)(this);
      }
      else if (iVar8 == iVar4) {
        (*(code *)PTR_clear_00550ee8)(this);
      }
      else if (iVar9 == iVar4) {
        (*(code *)PTR_selectAll_0054fc70)(this);
      }
      iVar2 = piVar3[9];
      piVar3[9] = iVar2 + -1;
      if ((iVar2 + -1 == 0) && (piVar3 != (int *)0x0)) {
        (**(code **)(*piVar3 + 4))(piVar3);
      }
    }
    else {
      uVar5 = *(undefined4 *)(param_1 + 0xc);
      *(undefined1 *)(iVar8 + 0xac) = 0;
      uVar5 = (*(code *)puVar10)(this,uVar5);
      iVar2 = (*(code *)PTR_minMark_0054cbb8)(this);
      iVar8 = (*(code *)PTR_maxMark_005487d0)(this);
      uVar1 = *(ushort *)(param_1 + 0x20);
      this[0xb9] = (QLineEdit)0x0;
      puVar10 = PTR_newMark_0054d874;
      iVar9 = *(int *)(this + 0xa4);
      if ((uVar1 & 8) == 0) {
        *(undefined4 *)(this + 0xb4) = uVar5;
        *(undefined4 *)(this + 0xb0) = uVar5;
      }
      (*(code *)puVar10)(this,uVar5,0);
      if (iVar9 < iVar2) {
        iVar2 = iVar9;
      }
      if (iVar8 < iVar9) {
        iVar8 = iVar9;
      }
      (*(code *)PTR_repaintArea_00551628)(this,iVar2,iVar8);
      *(undefined1 *)(*(int *)(this + 0xa0) + 0xbb) = 1;
    }
  }
  else {
    iVar2 = (*(code *)PTR_xPosToCursorPos_0054f7a8)(this,*(undefined4 *)(param_1 + 0xc));
    iVar2 = iVar2 - *(int *)(*(int *)(this + 0xa0) + 200);
    if ((-1 < iVar2) && (iVar2 <= *(int *)(*(int *)(this + 0xa0) + 0xcc))) {
      uVar5 = (*(code *)PTR_qwsDisplay_0054d6bc)();
      (*(code *)PTR_sendIMMouseEvent_00550f38)(uVar5,iVar2,1);
    }
  }
  return;
}


/* ==== QMultiLineEdit::setInputMethodEnable @ 00383a48 ==== */

/* QMultiLineEdit::setInputMethodEnable(bool) */

void __thiscall QMultiLineEdit::setInputMethodEnable(QMultiLineEdit *this,bool param_1)

{
  this[0x13c] = (QMultiLineEdit)param_1;
  return;
}


/* ==== QMultiLineEdit::setDefInputMethods @ 00383a50 ==== */

/* QMultiLineEdit::setDefInputMethods(unsigned short, unsigned short) */

void __thiscall
QMultiLineEdit::setDefInputMethods(QMultiLineEdit *this,ushort param_1,ushort param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  (*(code *)PTR_printf_0054b63c)
            (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3608,(uint)param_1,
             (uint)param_2);
  uVar3 = param_1 & 0x3fff;
  if (param_1 == 0) {
    uVar3 = 0x3fff;
  }
  *(ushort *)(this + 0x138) = (ushort)uVar3;
  if ((param_2 != 0) && ((param_2 & 0x3fff) != 0)) {
    *(ushort *)(this + 0x13a) = param_2;
    return;
  }
  uVar2 = 0;
  uVar1 = uVar3;
  do {
    if ((uVar1 & 1) != 0) break;
    uVar2 = uVar2 + 1;
    uVar1 = (int)uVar3 >> (uVar2 & 0x1f);
  } while (uVar2 != 0x10);
  *(ushort *)(this + 0x13a) = (ushort)(1 << (uVar2 & 0x1f)) & (ushort)uVar3;
  return;
}


/* ==== QMultiLineEdit::focusOutEvent @ 00386bc8 ==== */

/* QMultiLineEdit::focusOutEvent(QFocusEvent*) */

void QMultiLineEdit::focusOutEvent(QFocusEvent *param_1)

{
  undefined *puVar1;
  undefined *local_28 [2];
  undefined *local_20 [2];
  
  (*(code *)PTR_QCString_0054ab24)
            (local_20,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
  (*(code *)PTR_QCString_0054ab24)
            (local_28,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41c8);
  (*(code *)PTR_send_0054e530)(local_20,local_28);
  puVar1 = PTR_vtable_0054946c + 8;
  local_28[0] = puVar1;
  (*(code *)PTR__QGArray_0054a964)(local_28);
  local_20[0] = puVar1;
  (*(code *)PTR__QGArray_0054a964)(local_20);
  (*(code *)PTR_stopAutoScroll_00550ab0)(param_1);
  (*(code *)PTR_stop_005505ac)(*(undefined4 *)(*(int *)(param_1 + 0x108) + 0x2a4));
  puVar1 = PTR_updateCell_0055105c;
  if (param_1[0x100] != (QFocusEvent)0x0) {
    param_1[0x100] = (QFocusEvent)0x0;
    (*(code *)puVar1)(param_1,*(undefined4 *)(param_1 + 0x118),0,0);
  }
  return;
}


/* ==== QMultiLineEdit::stringShown @ 0038c1d4 ==== */

/* QMultiLineEdit::stringShown(int) const */

int QMultiLineEdit::stringShown(int param_1)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int in_a1;
  int iVar3;
  int *piVar4;
  undefined1 local_28;
  undefined1 local_27;
  int *local_24;
  int *local_20 [2];
  
  puVar2 = (undefined4 *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(in_a1 + 0x104));
  puVar1 = PTR_shared_null_0054e894;
  if ((puVar2 == (undefined4 *)0x0) || (piVar4 = (int *)*puVar2, piVar4 == (int *)0x0)) {
    (*(code *)PTR_QString_0054e1c4)(param_1,PTR_null_0054a4d0);
    return param_1;
  }
  iVar3 = *(int *)(*(int *)(in_a1 + 0x108) + 0x38);
  if (iVar3 != 1) {
    if (iVar3 == 2) {
      local_20[0] = *(int **)PTR_shared_null_0054e894;
      if (local_20[0] == (int *)0x0) {
        local_20[0] = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      }
      *local_20[0] = *local_20[0] + 1;
      local_27 = 0x2a;
      local_28 = 0;
      (*(code *)PTR_fill_00551be0)(local_20,&local_28,*(undefined4 *)(*piVar4 + 0xc));
      if ((local_20[0] != (int *)0x0) && (local_20[0][1] == 0)) {
        (*(code *)PTR_fromLatin1_0054e274)
                  (&local_24,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d8,0xffffffff
                  );
        (*(code *)PTR_operator__0054cdd4)(local_20,&local_24);
        iVar3 = *local_24;
        *local_24 = iVar3 + -1;
        if (iVar3 + -1 == 0) {
          if (local_24 == *(int **)puVar1) {
            *(undefined4 *)puVar1 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
      }
      (*(code *)PTR_QString_0054e1c4)(param_1,local_20);
      iVar3 = *local_20[0];
      *local_20[0] = iVar3 + -1;
      if (iVar3 + -1 != 0) {
        return param_1;
      }
      if (local_20[0] == *(int **)puVar1) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
      return param_1;
    }
    if ((iVar3 == 0) && ((*piVar4 == 0 || (*(int *)(*piVar4 + 4) != 0)))) {
      (*(code *)PTR_QString_0054e1c4)(param_1,piVar4);
      return param_1;
    }
  }
  (*(code *)PTR_fromLatin1_0054e274)
            (param_1,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d8,0xffffffff);
  return param_1;
}


/* ==== QMultiLineEdit::blinkTimerTimeout @ 0038c698 ==== */

/* QMultiLineEdit::blinkTimerTimeout() */

void __thiscall QMultiLineEdit::blinkTimerTimeout(QMultiLineEdit *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int *local_60;
  undefined1 auStack_5c [4];
  int local_58;
  undefined1 auStack_54 [16];
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  int local_30;
  undefined4 local_2c;
  int local_28;
  
  puVar2 = PTR_updateCell_0055105c;
  puVar1 = PTR_PTR_0054867c;
  uVar5 = *(undefined4 *)(this + 0x118);
  this[0x100] = (QMultiLineEdit)((byte)this[0x100] ^ 1);
  puVar1[0x4b01] = 1;
  (*(code *)puVar2)(this,uVar5,0,0);
  (*(code *)PTR_stringShown_00548d58)(&local_60,this,*(undefined4 *)(this + 0x118));
  iVar4 = local_60[3];
  if (*(int *)(this + 0x114) < local_60[3]) {
    iVar4 = *(int *)(this + 0x114);
  }
  iVar3 = (*(code *)PTR_mapToView_0054c508)(this,iVar4,*(undefined4 *)(this + 0x118));
  if (iVar3 < 1) {
    iVar4 = (*(code *)PTR_colXPos_00549350)(this,0,auStack_5c);
    uVar5 = 0;
  }
  else {
    uVar5 = (*(code *)PTR_mapToView_0054c508)(this,iVar4,*(undefined4 *)(this + 0x118));
    iVar4 = (*(code *)PTR_colXPos_00549350)(this,0,auStack_5c);
  }
  if ((iVar4 != 0) &&
     (iVar4 = (*(code *)PTR_rowYPos_0054b048)(this,*(undefined4 *)(this + 0x118),&local_58),
     iVar4 != 0)) {
    iVar4 = (**(code **)(*(int *)this + 0x1dc))(this,*(undefined4 *)(this + 0x118));
    local_28 = local_58 + iVar4 + -1;
    local_30 = local_58;
    local_34 = uVar5;
    local_2c = uVar5;
    (*(code *)PTR_viewRect_0054fc98)(auStack_54,this);
    (*(code *)PTR_intersect_0054f9a8)(&local_44,&local_34,auStack_54);
    (*(code *)PTR_repaint_00551084)
              (this,local_44,local_40,(local_3c - local_44) + 1,(local_38 - local_40) + 1,0);
  }
  iVar3 = *(int *)(this + 0x114);
  iVar4 = *(int *)(this + 0x140);
  puVar1[0x4b01] = 0;
  puVar1 = PTR_signalCursorPosChange_0054aa6c;
  if (iVar4 == iVar3) {
    iVar4 = *(int *)(this + 0x118);
    if (*(int *)(this + 0x144) == iVar4) goto LAB_0038c7b8;
  }
  else {
    iVar4 = *(int *)(this + 0x118);
  }
  *(int *)(this + 0x140) = iVar3;
  *(int *)(this + 0x144) = iVar4;
  (*(code *)puVar1)(this);
LAB_0038c7b8:
  iVar4 = *local_60;
  *local_60 = iVar4 + -1;
  if (iVar4 + -1 == 0) {
    if (*(int **)PTR_shared_null_0054e894 == local_60) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)(local_60);
  }
  return;
}


/* ==== QMultiLineEdit::clear @ 00392378 ==== */

/* QMultiLineEdit::clear() */

void __thiscall QMultiLineEdit::clear(QMultiLineEdit *this)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  
  puVar4 = PTR_shared_null_0054e894;
  local_28 = *(int **)PTR_shared_null_0054e894;
  if (local_28 == (int *)0x0) {
    local_28 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar2 = PTR_composeMode_0054fa10;
  *local_28 = *local_28 + 1;
  iVar5 = (*(code *)puVar2)(this);
  if (iVar5 != 0) {
    iVar5 = *(int *)(*(int *)(this + 0x108) + 0x2b0);
    if (iVar5 <= *(int *)(*(int *)(this + 0x108) + 0x2b8)) {
      do {
        (*(code *)PTR_textLine_0054d390)(&local_24,this,iVar5);
        iVar8 = *(int *)(this + 0x108);
        if (iVar5 == *(int *)(iVar8 + 0x2b0)) {
          iVar9 = *(int *)(iVar8 + 0x2ac);
          if (iVar5 != *(int *)(iVar8 + 0x2b8)) goto LAB_00392424;
LAB_00392540:
          iVar8 = *(int *)(iVar8 + 0x2b4);
        }
        else {
          iVar9 = 0;
          if (iVar5 == *(int *)(iVar8 + 0x2b8)) goto LAB_00392540;
LAB_00392424:
          iVar8 = local_24[3] + -1;
        }
        (*(code *)PTR_mid_0054eb40)(&local_2c,&local_24,iVar9,iVar8 - iVar9);
        (*(code *)PTR_operator___00550ff8)(&local_28,&local_2c);
        iVar8 = *local_2c;
        *local_2c = iVar8 + -1;
        if (iVar8 + -1 == 0) {
          if (local_2c == *(int **)puVar4) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
        iVar8 = *local_24;
        *local_24 = iVar8 + -1;
        if (iVar8 + -1 == 0) {
          if (local_24 == *(int **)puVar4) {
            *(undefined4 *)PTR_shared_null_0054e894 = 0;
          }
          (*(code *)PTR_deleteSelf_0054db6c)();
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 <= *(int *)(*(int *)(this + 0x108) + 0x2b8));
    }
  }
  (*(code *)PTR_text_00548fc4)(&local_30,this);
  puVar6 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0xc);
  puVar2 = PTR_QString_0054e1c4;
  *puVar6 = PTR_vtable_0054b97c + 8;
  puVar6[1] = 0;
  (*(code *)puVar2)(puVar6 + 2,&local_30);
  (*(code *)PTR_addUndoCmd_0054ebcc)(this,puVar6);
  iVar5 = *local_30;
  *local_30 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_30 == *(int **)puVar4) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_setEdited_0054c488)(this,1);
  puVar2 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  (**(code **)(**(int **)(this + 0x104) + 4))();
  puVar3 = PTR_fromLatin1_0054e274;
  *(undefined4 *)(this + 0x118) = 0;
  *(undefined4 *)(this + 0x114) = 0;
  (*(code *)puVar3)(&local_34,puVar2 + -0x35d8,0xffffffff);
  uVar7 = (*(code *)PTR_textWidth_0054ed90)(this,&local_34);
  iVar5 = *local_34;
  *local_34 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_34 == *(int **)puVar4) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  uVar10 = *(undefined4 *)(this + 0x104);
  (*(code *)PTR_fromLatin1_0054e274)(&local_38,puVar2 + -0x35d8,0xffffffff);
  iVar5 = (*(code *)PTR_operator_new_00549ef4)(0xc);
  (*(code *)PTR_QString_0054e1c4)(iVar5,&local_38);
  puVar2 = PTR_append_0054d92c;
  *(undefined1 *)(iVar5 + 8) = 1;
  *(undefined4 *)(iVar5 + 4) = uVar7;
  (*(code *)puVar2)(uVar10,iVar5);
  iVar5 = *local_38;
  *local_38 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_38 == *(int **)puVar4) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_setNumRowsAndTruncate_0054f23c)(this);
  (*(code *)PTR_setWidth_0054acc4)(this,uVar7);
  puVar2 = PTR_turnMark_00549e5c;
  this[0x10d] = (QMultiLineEdit)0x1;
  (*(code *)puVar2)(this,0);
  iVar5 = (*(code *)PTR_composeMode_0054fa10)(this);
  if (iVar5 != 0) {
    iVar5 = *(int *)(this + 0x108);
    *(undefined4 *)(iVar5 + 0x2b0) = 0;
    *(undefined4 *)(iVar5 + 0x2ac) = 0;
    if ((local_28 == (int *)0x0) || (local_28[1] != 0)) {
      (*(code *)PTR_insertAtAux_0054ef8c)(this,&local_28,0,0,0);
      (*(code *)PTR_recalcIM_00551e6c)(this);
    }
  }
  iVar5 = (*(code *)PTR_autoUpdate_00550ff0)(this);
  if (iVar5 == 0) {
    cVar1 = **(char **)(this + 0x108);
  }
  else {
    (*(code *)PTR_update_00549a2c)(this);
    cVar1 = **(char **)(this + 0x108);
  }
  if (cVar1 == '\0') {
    (*(code *)PTR_textChanged_0054c534)(this);
  }
  (*(code *)PTR_update_00549a2c)(this);
  iVar5 = *local_28;
  *local_28 = iVar5 + -1;
  if (iVar5 + -1 == 0) {
    if (local_28 == *(int **)puVar4) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return;
}


/* ==== QMultiLineEdit::mousePressEvent @ 003939c8 ==== */

/* QMultiLineEdit::mousePressEvent(QMouseEvent*) */

void __thiscall QMultiLineEdit::mousePressEvent(QMultiLineEdit *this,QMouseEvent *param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined *puVar12;
  int *piVar13;
  code *pcVar14;
  int *local_b8;
  int *local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 auStack_84 [8];
  undefined *local_7c [2];
  undefined *local_74 [2];
  undefined *local_6c [2];
  undefined *local_64 [2];
  undefined1 auStack_5c [28];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  if ((this[0x10c] == (QMultiLineEdit)0x0) && (this[0x13c] != (QMultiLineEdit)0x0)) {
    (*(code *)PTR_QGArray_0054a59c)(local_64);
    puVar12 = PTR_vtable_0054946c + 8;
    local_64[0] = puVar12;
    (*(code *)PTR_QGArray_0054f5a8)(local_6c,local_64);
    local_6c[0] = puVar12;
    (*(code *)PTR_QDataStream_0054f22c)(auStack_5c,local_6c,2);
    local_6c[0] = puVar12;
    (*(code *)PTR__QGArray_0054a964)(local_6c);
    (*(code *)PTR_operator<<_0054e058)(auStack_5c,(int)*(short *)(this + 0x13a));
    (*(code *)PTR_QCString_0054ab24)
              (local_74,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_7c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f9c);
    (*(code *)PTR_send_0054c12c)(local_74,local_7c,local_64);
    local_7c[0] = puVar12;
    (*(code *)PTR__QGArray_0054a964)(local_7c);
    local_74[0] = puVar12;
    (*(code *)PTR__QGArray_0054a964)(local_74);
    (*(code *)PTR__QDataStream_0054e60c)(auStack_5c);
    local_64[0] = puVar12;
    (*(code *)PTR__QGArray_0054a964)(local_64);
  }
  iVar2 = (*(code *)PTR_composeMode_0054fa10)(this);
  if (iVar2 != 0) {
    uVar3 = (*(code *)PTR_qwsDisplay_0054d6bc)();
    uVar4 = (*(code *)PTR_pixelPosToIMPos_00550b50)(this,param_1 + 0xc);
    (*(code *)PTR_sendIMMouseEvent_00550f38)(uVar3,uVar4,1);
    return;
  }
  (*(code *)PTR_stopAutoScroll_00550ab0)(this);
  uVar3 = *(undefined4 *)(param_1 + 0x10);
  iVar2 = *(int *)(this + 0x108);
  *(undefined4 *)(iVar2 + 0x29c) = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(iVar2 + 0x2a0) = uVar3;
  iVar2 = *(int *)(param_1 + 0x1c);
  if (iVar2 != 2) {
    if ((iVar2 != 4) && (iVar2 != 1)) {
      return;
    }
    (*(code *)PTR_pixelPosToCursorPos_00548eec)
              (this,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),&local_8c,
               &local_88);
    puVar12 = PTR_setCursorPixelPosition_00549e98;
    if ((*(ushort *)(param_1 + 0x20) & 8) == 0) {
      uVar4 = *(undefined4 *)(param_1 + 0x10);
      uVar3 = *(undefined4 *)(param_1 + 0xc);
      this[0x110] = (QMultiLineEdit)0x1;
      this[0x112] = (QMultiLineEdit)0x0;
      (*(code *)puVar12)(this,uVar3,uVar4,1);
      return;
    }
    pcVar14 = *(code **)(*(int *)this + 0x214);
    this[0x110] = (QMultiLineEdit)0x1;
    this[0x112] = (QMultiLineEdit)0x0;
    (*pcVar14)(this,local_88,local_8c,1);
    return;
  }
  piVar5 = (int *)(*(code *)PTR_operator_new_00549ef4)(0xf4);
  (*(code *)PTR_QPopupMenu_0054bb10)(piVar5,this,0);
  (*(code *)PTR_tr_0054a538)(&local_90,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f7c)
  ;
  piVar13 = piVar5 + 0x2f;
  local_40 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_90,0xffffffff,0xffffffff);
  iVar2 = *local_90;
  *local_90 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_90 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_tr_0054a538)(&local_94,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f74)
  ;
  local_3c = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_94,0xffffffff,0xffffffff);
  iVar2 = *local_94;
  *local_94 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_94 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_insertSeparator_00551524)(piVar13,0xffffffff);
  (*(code *)PTR_tr_0054a538)(&local_98,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f6c)
  ;
  local_38 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_98,0xffffffff,0xffffffff);
  iVar2 = *local_98;
  *local_98 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_98 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_tr_0054a538)(&local_9c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f68)
  ;
  local_34 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_9c,0xffffffff,0xffffffff);
  iVar2 = *local_9c;
  *local_9c = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_9c == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_tr_0054a538)(&local_a0,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f60)
  ;
  iVar2 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_a0,0xffffffff,0xffffffff);
  iVar6 = *local_a0;
  *local_a0 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_a0 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_tr_0054a538)(&local_a4,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x34e4)
  ;
  local_30 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_a4,0xffffffff,0xffffffff);
  iVar6 = *local_a4;
  *local_a4 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_a4 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_tr_0054a538)(&local_a8,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f58)
  ;
  iVar6 = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_a8,0xffffffff,0xffffffff);
  iVar7 = *local_a8;
  *local_a8 = iVar7 + -1;
  if (iVar7 + -1 == 0) {
    if (local_a8 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_insertSeparator_00551524)(piVar13,0xffffffff);
  (*(code *)PTR_tr_0054a538)(&local_ac,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3f50)
  ;
  local_2c = (*(code *)PTR_insertItem_0054e8a8)(piVar13,&local_ac,0xffffffff,0xffffffff);
  iVar7 = *local_ac;
  *local_ac = iVar7 + -1;
  if (iVar7 + -1 == 0) {
    if (local_ac == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_setItemEnabled_0055118c)
            (piVar13,local_40,*(int *)(*(int *)(this + 0x108) + 0x5c) != 0);
  (*(code *)PTR_setItemEnabled_0055118c)
            (piVar13,local_3c,*(int *)(*(int *)(this + 0x108) + 0x7c) != 0);
  if (this[0x10c] == (QMultiLineEdit)0x0) {
    iVar7 = (*(code *)PTR_hasMarkedText_005505e4)(this);
    uVar3 = 1;
    if (iVar7 == 0) goto LAB_00394148;
  }
  else {
LAB_00394148:
    uVar3 = 0;
  }
  (*(code *)PTR_setItemEnabled_0055118c)(piVar13,local_38,uVar3);
  uVar3 = (*(code *)PTR_hasMarkedText_005505e4)(this);
  (*(code *)PTR_setItemEnabled_0055118c)(piVar13,local_34,uVar3);
  if (this[0x10c] == (QMultiLineEdit)0x0) {
    uVar3 = (*(code *)PTR_clipboard_0054bb2c)();
    (*(code *)PTR_text_00550d18)(&local_b0,uVar3);
    (*(code *)PTR_setItemEnabled_0055118c)(piVar13,iVar2,local_b0[3] != 0);
    iVar7 = *local_b0;
    *local_b0 = iVar7 + -1;
    if (iVar7 + -1 == 0) {
      if (*(int **)PTR_shared_null_0054e894 == local_b0) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_b0);
    }
  }
  else {
    (*(code *)PTR_setItemEnabled_0055118c)(piVar13,iVar2,0);
  }
  uVar3 = (*(code *)PTR_clipboard_0054bb2c)();
  piVar8 = (int *)(*(code *)PTR_data_005507a0)(uVar3);
  if (piVar8 == (int *)0x0) {
LAB_003945d8:
    uVar3 = 0;
  }
  else {
    uVar3 = 0;
    if (this[0x10c] == (QMultiLineEdit)0x0) {
      iVar7 = 0;
      while( true ) {
        iVar9 = (**(code **)(*piVar8 + 8))(piVar8,iVar7);
        if (iVar9 == 0) break;
        iVar10 = (*(code *)PTR_qstrnicmp_0054ea5c)(iVar9,PTR_UINT_005486a0 + 0x7050,5);
        if (iVar10 == 0) {
          iVar9 = (*(code *)PTR_qstrnicmp_0054ea5c)(iVar9 + 5,PTR_UINT_005486a0 + 0x620,5);
          uVar3 = 1;
          if (iVar9 != 0) goto LAB_00394310;
        }
        iVar7 = iVar7 + 1;
      }
      goto LAB_003945d8;
    }
  }
LAB_00394310:
  (*(code *)PTR_setItemEnabled_0055118c)(piVar13,local_30,uVar3);
  if (this[0x10c] == (QMultiLineEdit)0x0) {
    (*(code *)PTR_text_00548fc4)(&local_b4,this);
    (*(code *)PTR_setItemEnabled_0055118c)(piVar13,iVar6,local_b4[3] != 0);
    iVar7 = *local_b4;
    *local_b4 = iVar7 + -1;
    if (iVar7 + -1 == 0) {
      if (*(int **)PTR_shared_null_0054e894 == local_b4) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_b4);
    }
  }
  else {
    (*(code *)PTR_setItemEnabled_0055118c)(piVar13,iVar6,0);
  }
  if (((this[0x10e] != (QMultiLineEdit)0x0) && (*(int *)(this + 0x11c) == 0)) &&
     (*(int *)(this + 0x120) == 0)) {
    iVar9 = *(int *)(this + 0x128);
    iVar7 = (**(code **)**(undefined4 **)(this + 0x104))();
    bVar1 = false;
    if (iVar9 != iVar7 + -1) goto LAB_003943d4;
    iVar7 = *(int *)(this + 0x124);
    puVar11 = (undefined4 *)
              (*(code *)PTR_locate_0054b508)
                        (*(undefined4 *)(this + 0x104),*(undefined4 *)(this + 0x128));
    piVar8 = (int *)0x0;
    if (puVar11 != (undefined4 *)0x0) {
      piVar8 = (int *)*puVar11;
    }
    bVar1 = true;
    if (iVar7 == *(int *)(*piVar8 + 0xc)) goto LAB_003943d4;
  }
  bVar1 = false;
LAB_003943d4:
  (*(code *)PTR_text_00548fc4)(&local_b8,this);
  (*(code *)PTR_setItemEnabled_0055118c)(piVar13,local_2c,local_b8[3] != 0 && !bVar1);
  iVar7 = *local_b8;
  *local_b8 = iVar7 + -1;
  if (iVar7 + -1 == 0) {
    if (*(int **)PTR_shared_null_0054e894 == local_b8) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)(local_b8);
  }
  iVar7 = (*(code *)PTR_exec_0054f344)(piVar5,param_1 + 0x14,0);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))(piVar5);
  }
  if (local_40 == iVar7) {
    (*(code *)PTR_undo_00549bd8)(this);
  }
  else if (local_3c == iVar7) {
    (*(code *)PTR_redo_0054aebc)(this);
  }
  else if (local_38 == iVar7) {
    (*(code *)PTR_cut_0054be5c)(this);
  }
  else if (local_34 == iVar7) {
    (*(code *)PTR_copy_0054f968)(this);
  }
  else if (iVar2 == iVar7) {
    (*(code *)PTR_paste_00550730)(this);
  }
  else if (local_30 == iVar7) {
    (*(code *)PTR_pos_005492b0)(auStack_84);
    (*(code *)PTR_pasteSpecial_00549b98)(this,auStack_84);
  }
  else if (iVar6 == iVar7) {
    (*(code *)PTR_clear_00551b3c)(this);
  }
  else if (local_2c == iVar7) {
    (*(code *)PTR_selectAll_0054f788)(this);
  }
  return;
}


/* ==== QMultiLineEdit::paintCell @ 003952dc ==== */

/* QMultiLineEdit::paintCell(QPainter*, int, int) */

void QMultiLineEdit::paintCell(QPainter *param_1,int param_2,int param_3)

{
  short sVar1;
  double dVar2;
  double dVar3;
  undefined *puVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  undefined *puVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  undefined4 *puVar16;
  undefined4 *puVar17;
  int iVar18;
  code *pcVar19;
  undefined *puVar20;
  int iVar21;
  uint in_fcsr;
  undefined1 local_220;
  undefined1 local_21f;
  int *local_21c;
  int local_218;
  int local_214;
  int local_210;
  int local_20c;
  undefined *local_208 [2];
  undefined *local_200 [2];
  undefined *local_1f8 [2];
  undefined1 auStack_1f0 [4];
  int local_1ec;
  undefined1 auStack_1e8 [4];
  int local_1e4;
  undefined *local_1e0 [2];
  undefined1 auStack_1d8 [12];
  undefined1 auStack_1cc [12];
  int local_1c0 [3];
  int local_1b4;
  undefined1 auStack_1b0 [24];
  undefined4 local_198 [8];
  double local_178;
  double local_170;
  undefined1 auStack_168 [264];
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int *local_44;
  int **local_40;
  undefined1 *local_3c;
  
  local_44 = (int *)(*(code *)PTR_colorGroup_0054b080)();
  local_3c = auStack_1cc;
  (*(code *)PTR_QFontMetrics_00550b7c)(local_3c,param_2 + 0x1c);
  local_40 = &local_21c;
  (*(code *)PTR_stringShown_00548d58)(local_40,param_1,param_3);
  puVar9 = PTR_PTR_0054867c;
  if ((local_21c != (int *)0x0) && (local_21c[1] == 0)) {
    uVar5 = (*(code *)PTR_name_0054bda4)(param_1,PTR_UINT_005486a0 + 0x1038);
    (*(code *)PTR_qWarning_0054a494)
              (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x34d0,uVar5,param_3);
    goto LAB_0039587c;
  }
  local_54 = *(int *)(param_1 + 0xe8);
  local_58 = *(int *)(param_1 + 0xe4);
  iVar11 = *(int *)(PTR_PTR_0054867c + 0x4b08);
  local_60 = (*(int *)(param_1 + 0xec) - local_58) + 1;
  local_5c = (*(int *)(param_1 + 0xf0) - local_54) + 1;
  if (iVar11 == 0) {
    (*(code *)PTR_qAddPostRoutine_00549670)(PTR_LAB_00548744 + 0x3798);
    iVar11 = (*(code *)PTR_operator_new_00549ef4)(0x10);
    (*(code *)PTR_QPixmap_0054adc8)(iVar11);
    *(int *)(puVar9 + 0x4b08) = iVar11;
  }
  if ((*(int *)(*(int *)(iVar11 + 0xc) + 4) < local_60) ||
     (*(int *)(*(int *)(iVar11 + 0xc) + 8) < local_5c)) {
    (*(code *)PTR_resize_0054cea0)(iVar11,local_60,local_5c);
  }
  local_48 = *(int *)(puVar9 + 0x4b08);
  if (local_48 == 0) {
    (*(code *)PTR_qWarning_0054a494)
              (PTR_UINT_005486a0 + -0x275c,
               PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x349c,
               PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3544,0x2ec);
  }
  (*(code *)PTR_fill_0054bb1c)(local_48,*(int *)(*local_44 + 0x24) + 8);
  (*(code *)PTR_QPainter_0054fedc)(auStack_168,local_48);
  (*(code *)PTR_setFont_00551cb0)(auStack_168,param_2 + 0x1c);
  uVar8 = (undefined4)((ulonglong)(double)-local_54 >> 0x20);
  (*(code *)PTR_translate_0054a82c)(auStack_168);
  uVar5 = (*(code *)(PTR_LAB_00548744 + 0x3dd0))(local_3c);
  (*(code *)PTR_setTabStops_0054f6d0)(auStack_168,uVar5);
  if (param_1[0x10e] == (QPainter)0x0) {
    iVar11 = (*(code *)PTR_composeMode_0054fa10)(param_1);
    if (iVar11 != 0) {
      iVar11 = *(int *)(param_1 + 0x108);
      if ((*(int *)(iVar11 + 0x2b0) <= param_3) && (param_3 <= *(int *)(iVar11 + 0x2b8))) {
        iVar15 = local_21c[3];
        if (param_3 == *(int *)(iVar11 + 0x2b0)) {
          uVar5 = *(undefined4 *)(iVar11 + 0x2ac);
        }
        else {
          uVar5 = 0;
        }
        if (param_3 == *(int *)(iVar11 + 0x2b8)) {
          iVar11 = *(int *)(iVar11 + 0x2b4);
        }
        else {
          iVar11 = iVar15;
        }
        iVar18 = (*(code *)PTR_mapToView_0054c508)(param_1,uVar5,param_3);
        puVar9 = PTR_qt_im_compose_background_0054a360;
        iVar11 = (*(code *)PTR_mapToView_0054c508)(param_1,iVar11,param_3);
        if (*(int *)puVar9 == 0) {
          (*(code *)PTR_setPen_00550670)(auStack_168,*(int *)(*local_44 + 0x18) + 8);
          (*(code *)PTR_drawLine_0054bef8)
                    (auStack_168,iVar18,*(short *)(param_1 + 0xd8) + -2,iVar11,
                     *(short *)(param_1 + 0xd8) + -2);
        }
        else {
          if (iVar15 == 0) {
            iVar11 = iVar11 + 3;
          }
          uVar5 = (**(code **)(*(int *)param_1 + 0x1dc))(param_1,param_3);
          (*(code *)PTR_fillRect_0054ea68)
                    (auStack_168,iVar18 + -2,0,iVar11 - (iVar18 + -2),uVar5,*(undefined4 *)puVar9);
        }
      }
      iVar11 = *(int *)(param_1 + 0x120);
      iVar15 = *(int *)(param_1 + 0x128);
      if ((((iVar11 < iVar15) ||
           ((iVar11 == iVar15 && (*(int *)(param_1 + 0x11c) < *(int *)(param_1 + 0x124))))) &&
          (iVar11 <= param_3)) && (param_3 <= iVar15)) {
        if (param_3 == iVar11) {
          local_4c = *(int *)(param_1 + 0x11c);
        }
        else {
          local_4c = 0;
        }
        if (param_3 != iVar15) goto LAB_00395974;
        iVar11 = *(int *)(param_1 + 0x124);
        goto LAB_0039551c;
      }
    }
LAB_00395514:
    local_4c = 0;
    iVar11 = 0;
  }
  else {
    (*(code *)PTR_getMarkedRegion_0054cedc)
              (param_1,&local_214,&local_218,&local_20c,&local_210,uVar8);
    if ((param_3 < local_214) || (local_20c < param_3)) goto LAB_00395514;
    iVar11 = local_210;
    if (param_3 == local_214) {
      local_4c = local_218;
      if (param_3 != local_20c) goto LAB_00395974;
    }
    else if (param_3 == local_20c) {
      local_4c = 0;
    }
    else {
      local_4c = 0;
LAB_00395974:
      iVar11 = local_21c[3];
    }
  }
LAB_0039551c:
  (*(code *)PTR_setPen_00550670)(auStack_168,*(int *)(*local_44 + 0x18) + 8);
  piVar6 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(param_1 + 0x104),param_3);
  iVar15 = 0;
  if (piVar6 != (int *)0x0) {
    iVar15 = *piVar6;
  }
  iVar18 = *(int *)(*(int *)(param_1 + 0x108) + 0x30);
  iVar15 = *(int *)(iVar15 + 4);
  iVar21 = (int)*(short *)(param_1 + 0xda) + iVar18 * -2;
  (*(code *)PTR_fontMetrics_0054b0d8)(auStack_1d8,auStack_168);
  if (local_21c[3] == 0) {
    puVar9 = PTR_null_00550c74;
  }
  else {
    puVar9 = (undefined *)local_21c[1];
  }
  local_21f = puVar9[1];
  local_220 = *puVar9;
  iVar7 = (*(code *)PTR_leftBearing_0054cd3c)(auStack_1d8,&local_220);
  iVar18 = iVar18 - iVar7;
  (*(code *)PTR__QFontMetrics_0054e714)(auStack_1d8);
  iVar13 = *(int *)(param_1 + 0x108);
  iVar7 = *(int *)(iVar13 + 0x10);
  if ((iVar7 == 0x24) || (iVar7 == 4)) {
    iVar18 = iVar18 + (iVar21 - iVar15) / 2;
LAB_0039560c:
    sVar1 = *(short *)(param_1 + 0xd8);
    iVar21 = ((int)*(short *)(param_1 + 0xda) - *(int *)(iVar13 + 0x30)) - iVar18;
    iVar15 = (uint)(iVar7 == 1) << 8;
  }
  else {
    if (iVar7 != 2) goto LAB_0039560c;
    iVar18 = iVar18 + (iVar21 - iVar15);
    sVar1 = *(short *)(param_1 + 0xd8);
    iVar21 = ((int)*(short *)(param_1 + 0xda) - *(int *)(iVar13 + 0x30)) - iVar18;
    iVar15 = 0;
  }
  (*(code *)PTR_drawText_00549af4)
            (auStack_168,iVar18,0,iVar21,(int)sVar1,iVar15,local_40,0xffffffff,0,0);
  if (local_4c != iVar11) {
    iVar7 = local_21c[3];
    iVar15 = (*(code *)PTR_mapToView_0054c508)(param_1,local_4c,param_3);
    iVar21 = (*(code *)PTR_mapToView_0054c508)(param_1,iVar11,param_3);
    if (local_4c == 0) {
      iVar15 = iVar15 + -2;
      if (iVar11 == iVar7) goto LAB_00395c24;
    }
    else if (iVar11 == iVar7) {
LAB_00395c24:
      iVar21 = iVar21 + 3;
    }
    (*(code *)PTR_setClipping_00550ebc)(auStack_168,1);
    iVar7 = iVar15 - local_58;
    local_1b4 = (**(code **)(*(int *)param_1 + 0x1dc))(param_1,param_3);
    local_1c0[2] = iVar7 + (iVar21 - iVar15) + -1;
    local_1b4 = local_1b4 + -1;
    local_1c0[1] = 0;
    local_1c0[0] = iVar7;
    (*(code *)PTR_setClipRect_0054d944)(auStack_168,local_1c0);
    uVar5 = (**(code **)(*(int *)param_1 + 0x1dc))(param_1,param_3);
    uVar8 = (*(code *)PTR_brush_0054add0)(local_44,0xc);
    (*(code *)PTR_fillRect_0054ea68)(auStack_168,iVar15,0,iVar21 - iVar15,uVar5,uVar8);
    (*(code *)PTR_setPen_00550670)(auStack_168,*(int *)(*local_44 + 0x34) + 8);
    (*(code *)PTR_drawText_00549af4)
              (auStack_168,iVar18,0,
               ((int)*(short *)(param_1 + 0xda) - *(int *)(*(int *)(param_1 + 0x108) + 0x30)) -
               iVar18,(int)*(short *)(param_1 + 0xd8),
               (uint)(*(int *)(*(int *)(param_1 + 0x108) + 0x10) == 1) << 8,local_40,0xffffffff,0,0)
    ;
    (*(code *)PTR_setClipping_00550ebc)(auStack_168,0);
  }
  if (((param_3 == *(int *)(param_1 + 0x118)) && (param_1[0x100] != (QPainter)0x0)) &&
     (param_1[0x10c] == (QPainter)0x0)) {
    iVar15 = local_21c[3];
    if (*(int *)(param_1 + 0x114) < local_21c[3]) {
      iVar15 = *(int *)(param_1 + 0x114);
    }
    iVar18 = (*(code *)PTR_mapToView_0054c508)(param_1,iVar15,param_3);
    if (iVar18 < 1) {
      local_50 = 0;
    }
    else {
      local_50 = (*(code *)PTR_mapToView_0054c508)(param_1,iVar15,param_3);
    }
    iVar15 = (*(code *)PTR_hasFocus_00550dd0)(param_1);
    if ((iVar15 != 0) || (*(char *)(*(int *)(param_1 + 0x108) + 0x41) != '\0')) {
      (*(code *)PTR_setPen_00550670)(auStack_168,*(int *)(*local_44 + 0x18) + 8);
      iVar15 = (*(code *)PTR_composeMode_0054fa10)(param_1);
      if ((iVar15 == 0) || (local_4c == iVar11)) {
        (*(code *)PTR_cursorPoint_0054aa14)(auStack_1f0,param_1);
        local_1ec = local_1ec - *(int *)(param_1 + 200);
        (*(code *)PTR_mapToGlobal_0054aec8)(auStack_1e8,param_1,auStack_1f0);
        puVar9 = PTR_CursorLastTopY_00549070;
        iVar11 = (*(code *)PTR_height_00549848)(local_3c);
        puVar4 = PTR_CursorLastBotY_0055090c;
        puVar20 = PTR_QGArray_0054a59c;
        if ((local_1e4 != *(int *)puVar9) ||
           (local_1e4 + iVar11 != *(int *)PTR_CursorLastBotY_0055090c)) {
          *(int *)puVar9 = local_1e4;
          *(int *)puVar4 = local_1e4 + iVar11;
          (*(code *)puVar20)(local_1e0);
          puVar20 = PTR_vtable_0054946c + 8;
          local_1e0[0] = puVar20;
          (*(code *)PTR_QGArray_0054f5a8)(local_208,local_1e0);
          local_208[0] = puVar20;
          (*(code *)PTR_QDataStream_0054f22c)(auStack_1b0,local_208,2);
          local_208[0] = puVar20;
          (*(code *)PTR__QGArray_0054a964)(local_208);
          uVar5 = (*(code *)PTR_operator<<_0054d628)(auStack_1b0,*(undefined4 *)puVar9);
          (*(code *)PTR_operator<<_0054d628)(uVar5,*(undefined4 *)puVar4);
          (*(code *)PTR_QCString_0054ab24)
                    (local_200,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
          (*(code *)PTR_QCString_0054ab24)
                    (local_1f8,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4014);
          (*(code *)PTR_send_0054c12c)(local_200,local_1f8,local_1e0);
          local_1f8[0] = puVar20;
          (*(code *)PTR__QGArray_0054a964)(local_1f8);
          local_200[0] = puVar20;
          (*(code *)PTR__QGArray_0054a964)(local_200);
          (*(code *)PTR_qDebug_00548b00)
                    (PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x3ff8,
                     *(undefined4 *)puVar9,*(undefined4 *)puVar4);
          (*(code *)PTR__QDataStream_0054e60c)(auStack_1b0);
          local_1e0[0] = puVar20;
          (*(code *)PTR__QGArray_0054a964)(local_1e0);
        }
        iVar11 = (*(code *)PTR_height_00549848)(local_3c);
        (*(code *)PTR_drawLine_0054bef8)(auStack_168,local_50,0,local_50,iVar11 + -2);
      }
      puVar10 = (undefined4 *)(*(code *)PTR_worldMatrix_0054bda8)(param_2);
      puVar16 = local_198;
      puVar17 = puVar10 + 0xc;
      do {
        uVar5 = *puVar10;
        uVar8 = puVar10[1];
        uVar12 = puVar10[2];
        uVar14 = puVar10[3];
        puVar10 = puVar10 + 4;
        *puVar16 = uVar5;
        puVar16[1] = uVar8;
        puVar16[2] = uVar12;
        puVar16[3] = uVar14;
        puVar16 = puVar16 + 4;
      } while (puVar10 != puVar17);
      if (PTR_PTR_0054867c[0x4b01] == '\0') {
        pcVar19 = *(code **)(*(int *)param_1 + 0x18c);
        uVar5 = (*(code *)PTR_height_00549848)(local_3c);
        if ((((in_fcsr | 3) ^ 2) & 3) == 0) {
          dVar2 = ROUND((double)local_50 + local_178);
        }
        else {
          dVar2 = FLOOR((double)local_50 + local_178);
        }
        if ((((in_fcsr | 3) ^ 2) & 3) == 0) {
          dVar3 = ROUND(local_170 + 0.0);
        }
        else {
          dVar3 = FLOOR(local_170 + 0.0);
        }
        (*pcVar19)(param_1,(int)dVar2,(int)dVar3,1,uVar5,1);
      }
    }
  }
  (*(code *)PTR_end_005489c0)(auStack_168);
  (*(code *)PTR_drawPixmap_0054eb0c)(param_2,local_58,local_54,local_48,0,0,local_60,local_5c);
  (*(code *)PTR__QPainter_00551ed0)(auStack_168);
LAB_0039587c:
  iVar11 = *local_21c;
  *local_21c = iVar11 + -1;
  if (iVar11 + -1 == 0) {
    if (local_21c == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR__QFontMetrics_0054e714)(local_3c);
  return;
}

