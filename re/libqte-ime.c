
/* ==== QLineEdit::signalCursorPosChange @ 000dea50 ==== */

/* QLineEdit::signalCursorPosChange() */

void __thiscall QLineEdit::signalCursorPosChange(QLineEdit *this)

{
                    /* WARNING: Could not recover jumptable at 0x000dea68. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_activate_signal_0054ae18)(this,PTR_LAB_0054868c + 0x2610);
  return;
}


/* ==== QMultiLineEdit::signalCursorPosChange @ 000f74a8 ==== */

/* QMultiLineEdit::signalCursorPosChange(int, int) */

void __thiscall QMultiLineEdit::signalCursorPosChange(QMultiLineEdit *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  code *pcVar4;
  undefined1 auStack_20 [4];
  undefined4 *local_1c;
  
  iVar1 = (*(code *)PTR_receivers_00550260)(this,PTR_LAB_0054868c + 0x38b4);
  if ((iVar1 == 0) || ((*(uint *)(this + 4) & 0x10) != 0)) {
    return;
  }
  (*(code *)PTR_QGListIterator_0054fc88)(auStack_20,iVar1);
  while ((local_1c != (undefined4 *)0x0 && (piVar3 = (int *)*local_1c, piVar3 != (int *)0x0))) {
    (*(code *)PTR_operator___0054d810)(auStack_20);
    iVar2 = *piVar3;
    iVar1 = piVar3[4];
    *(QMultiLineEdit **)(iVar2 + 0x20) = this;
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


/* ==== QWidget::focusInEvent @ 002f932c ==== */

/* QWidget::focusInEvent(QFocusEvent*) */

void QWidget::focusInEvent(QFocusEvent *param_1)

{
  if (((*(uint *)(param_1 + 0x40) >> 4 & 0xf) == 0) && ((*(uint *)(param_1 + 0x3c) & 1) != 0)) {
    return;
  }
  (*(code *)PTR_update_00549a2c)();
  if ((*(uint *)(param_1 + 0x38) & 0x1000) != 0) {
    (**(code **)(*(int *)param_1 + 0x14c))(param_1);
  }
  (**(code **)(*(int *)param_1 + 0x18c))
            (param_1,((*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c)) + 1) / 2,0,1,
             (*(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50)) + 1,0);
  return;
}


/* ==== QButton::focusInEvent @ 003161c4 ==== */

/* QButton::focusInEvent(QFocusEvent*) */

void QButton::focusInEvent(QFocusEvent *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003161d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_focusInEvent_0054f5d8)();
  return;
}


/* ==== QComboBox::focusInEvent @ 0031a2e0 ==== */

/* QComboBox::focusInEvent(QFocusEvent*) */

void QComboBox::focusInEvent(QFocusEvent *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x0031a2f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_focusInEvent_0054f5d8)();
  return;
}


/* ==== QGroupBox::focusInEvent @ 003275b0 ==== */

/* QGroupBox::focusInEvent(QFocusEvent*) */

void QGroupBox::focusInEvent(QFocusEvent *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003275c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_fixFocus_0054bfd8)();
  return;
}


/* ==== QLineEdit::cursorPosition @ 0033a02c ==== */

/* QLineEdit::cursorPosition() const */

undefined4 __thiscall QLineEdit::cursorPosition(QLineEdit *this)

{
  return *(undefined4 *)(this + 0xa4);
}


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


/* ==== QLineEdit::slotCursorPosChange @ 0033c968 ==== */

/* QLineEdit::slotCursorPosChange() */

void __thiscall QLineEdit::slotCursorPosChange(QLineEdit *this)

{
  bool bVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined *puVar5;
  uint uVar6;
  undefined1 local_78;
  undefined1 local_77;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  undefined *local_58 [2];
  undefined *local_50 [2];
  undefined *local_48 [2];
  undefined *local_40 [2];
  undefined1 auStack_38 [24];
  
  if ((*(ushort *)(this + 0xc4) & 0x18) != 0) {
    (*(code *)PTR_text_0054a620)(&local_60,this);
    if ((local_60 == (int *)0x0) || (bVar1 = true, local_60[1] != 0)) {
      (*(code *)PTR_text_0054a620)(&local_64,this);
      iVar3 = *local_64;
      bVar1 = local_64[3] == 0;
      *local_64 = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (*(int **)PTR_shared_null_0054e894 == local_64) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
    }
    iVar3 = *local_60;
    *local_60 = iVar3 + -1;
    if (iVar3 + -1 == 0) {
      if (local_60 == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_60);
    }
    if (!bVar1) {
      iVar3 = (*(code *)PTR_cursorPosition_0054a508)(this);
      puVar2 = PTR_vtable_0054946c;
      uVar6 = 0;
      if (0 < iVar3) {
        uVar6 = iVar3 - 1;
      }
      (*(code *)PTR_QGArray_0054a59c)(local_40);
      puVar5 = puVar2 + 8;
      local_40[0] = puVar5;
      (*(code *)PTR_QGArray_0054f5a8)(local_48,local_40);
      local_48[0] = puVar5;
      (*(code *)PTR_QDataStream_0054f22c)(auStack_38,local_48,2);
      local_48[0] = puVar5;
      (*(code *)PTR__QGArray_0054a964)(local_48);
      (*(code *)PTR_text_0054a620)(&local_6c,this);
      if (uVar6 < (uint)local_6c[3]) {
        puVar5 = (undefined *)(uVar6 * 2 + local_6c[1]);
      }
      else {
        puVar5 = PTR_null_00550c74;
      }
      local_77 = puVar5[1];
      local_78 = *puVar5;
      (*(code *)PTR_QString_00550d64)(&local_68,&local_78);
      (*(code *)PTR_operator<<_005495ac)(auStack_38,&local_68);
      iVar3 = *local_68;
      *local_68 = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_68 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar3 = *local_6c;
      *local_6c = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_6c == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)(local_6c);
      }
      (*(code *)PTR_QString_0054a6ec)
                (&local_5c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x404c);
      if ((*(ushort *)(this + 0xc4) & 8) == 0) {
        (*(code *)PTR_QString_0054a6ec)
                  (&local_74,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4038);
        (*(code *)PTR_operator___00550ff8)(&local_5c,&local_74);
        iVar3 = *local_74 + -1;
        *local_74 = iVar3;
      }
      else {
        (*(code *)PTR_QString_0054a6ec)
                  (&local_70,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4044);
        (*(code *)PTR_operator___00550ff8)(&local_5c,&local_70);
        iVar3 = *local_70 + -1;
        *local_70 = iVar3;
        local_74 = local_70;
      }
      if (iVar3 == 0) {
        if (local_74 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      uVar4 = (*(code *)PTR_ascii_005510e8)(&local_5c);
      (*(code *)PTR_QCString_0054ab24)(local_50,uVar4);
      (*(code *)PTR_QCString_0054ab24)
                (local_58,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x402c);
      (*(code *)PTR_send_0054c12c)(local_50,local_58,local_40);
      local_58[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_58);
      local_50[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_50);
      iVar3 = *local_5c;
      *local_5c = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_5c == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR__QDataStream_0054e60c)(auStack_38);
      local_40[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_40);
    }
  }
  return;
}


/* ==== QLineEdit::xPosToCursorPos @ 0033ce84 ==== */

/* QLineEdit::xPosToCursorPos(int) const */

uint __thiscall QLineEdit::xPosToCursorPos(QLineEdit *this,int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  uint uVar7;
  int iVar8;
  undefined1 local_38;
  undefined1 local_37;
  undefined1 auStack_34 [4];
  int *local_30;
  undefined1 auStack_2c [12];
  
  iVar8 = *(int *)(this + 0xa8);
  (*(code *)PTR_QFont_0054a37c)(auStack_34,this + 0x68);
  (*(code *)PTR_QFontMetrics_00550b7c)(auStack_2c,auStack_34);
  (*(code *)PTR__QFont_0054bc80)(auStack_34);
  (*(code *)PTR_displayText_0054e8c0)(&local_30,this);
  iVar2 = (*(code *)PTR_frameW_0054f314)(this);
  iVar2 = (param_1 - iVar2) + -2;
  if (local_30[3] < 1) {
    uVar7 = 0;
  }
  else {
    uVar7 = 0;
    bVar1 = local_30[3] != 0;
    do {
      puVar6 = PTR_null_00550c74;
      if (bVar1) {
        puVar6 = (undefined *)(uVar7 * 2 + local_30[1]);
      }
      local_37 = puVar6[1];
      local_38 = *puVar6;
      iVar3 = (*(code *)PTR_width_0054f388)(auStack_2c,&local_38);
      iVar5 = iVar8 - iVar2;
      iVar4 = (iVar8 + iVar3) - iVar2;
      if (iVar5 < 0) {
        iVar5 = -iVar5;
      }
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if (iVar5 < iVar4) break;
      uVar7 = uVar7 + 1;
      bVar1 = uVar7 < (uint)local_30[3];
      iVar8 = iVar8 + iVar3;
    } while ((int)uVar7 < local_30[3]);
  }
  iVar8 = *local_30;
  *local_30 = iVar8 + -1;
  if (iVar8 + -1 == 0) {
    if (*(int **)PTR_shared_null_0054e894 == local_30) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)(local_30);
  }
  (*(code *)PTR__QFontMetrics_0054e714)(auStack_2c);
  return uVar7;
}


/* ==== QLineEdit::setCursorPosition @ 0033eea4 ==== */

/* QLineEdit::setCursorPosition(int) */

void __thiscall QLineEdit::setCursorPosition(QLineEdit *this,int param_1)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = PTR_blinkOn_0054dc10;
  iVar3 = *(int *)(this + 0xa4);
  if (iVar3 == param_1) {
    return;
  }
  iVar2 = *(int *)(*(int *)(this + 0x9c) + 0xc);
  if (iVar2 < param_1) {
    if (-1 < iVar2) goto LAB_0033ef00;
LAB_0033ef6c:
    param_1 = 0;
  }
  else if (param_1 < 0) goto LAB_0033ef6c;
  iVar2 = param_1;
LAB_0033ef00:
  iVar4 = iVar2;
  if ((iVar3 <= iVar2) && (iVar4 = iVar3, iVar3 < iVar2)) {
    iVar3 = iVar2;
  }
  *(int *)(this + 0xa4) = iVar2;
  (*(code *)puVar1)(this);
                    /* WARNING: Could not recover jumptable at 0x0033ef58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_repaintArea_00551628)(this,iVar4,iVar3);
  return;
}


/* ==== QListBox::focusInEvent @ 00347454 ==== */

/* QListBox::focusInEvent(QFocusEvent*) */

void QListBox::focusInEvent(QFocusEvent *param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = PTR_reason_0054e6f0;
  iVar2 = *(int *)(param_1 + 0xc0);
  *(undefined4 *)(iVar2 + 0x58) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x54) = 0xffffffff;
  iVar2 = (*(code *)puVar1)();
  if (iVar2 == 0) {
    if (*(int *)(*(int *)(param_1 + 0xc0) + 0x10) == 0) {
      return;
    }
  }
  else if ((*(int **)(param_1 + 0xc0))[4] == 0) {
    iVar2 = **(int **)(param_1 + 0xc0);
    if (iVar2 == 0) {
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x00347528. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)param_1 + 0x220))(param_1,iVar2);
    return;
  }
  uVar3 = (*(code *)PTR_currentItem_0054ab1c)();
                    /* WARNING: Could not recover jumptable at 0x003474d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_updateItem_0054c194)(param_1,uVar3);
  return;
}


/* ==== QListView::focusInEvent @ 003571b4 ==== */

/* QListView::focusInEvent(QFocusEvent*) */

void QListView::focusInEvent(QFocusEvent *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0xc0) + 0x14);
  if (iVar1 != 0) {
LAB_003571f4:
                    /* WARNING: Could not recover jumptable at 0x00357200. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_repaintItem_0054e760)(param_1,iVar1);
    return;
  }
  iVar1 = (*(code *)PTR_firstChild_0054fd30)(param_1,0);
  if (iVar1 != 0) {
    iVar1 = (*(code *)PTR_reason_0054e6f0)();
    if (iVar1 != 0) {
      iVar3 = *(int *)(param_1 + 0xc0);
      uVar2 = (*(code *)PTR_firstChild_0054fd30)(param_1);
      iVar1 = *(int *)(param_1 + 0xc0);
      *(undefined4 *)(iVar3 + 0x14) = uVar2;
      (*(code *)PTR_currentChanged_005517b4)(param_1,*(undefined4 *)(iVar1 + 0x14));
      iVar1 = *(int *)(*(int *)(param_1 + 0xc0) + 0x14);
      goto LAB_003571f4;
    }
  }
  return;
}


/* ==== QMenuBar::focusInEvent @ 0037f9f0 ==== */

/* QMenuBar::focusInEvent(QFocusEvent*) */

void QMenuBar::focusInEvent(QFocusEvent *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  code *UNRECOVERED_JUMPTABLE;
  int iVar5;
  
  if (*(int *)(param_1 + 0xc0) < 0) {
    iVar5 = -1;
    while( true ) {
      iVar5 = iVar5 + 1;
      iVar2 = (**(code **)**(undefined4 **)(param_1 + 0xc4))();
      if (iVar2 <= iVar5) break;
      piVar3 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(param_1 + 0xc4),iVar5);
      if ((((piVar3 != (int *)0x0) && (*piVar3 != 0)) &&
          (uVar4 = *(uint *)(*piVar3 + 0x24), (uVar4 & 2) != 0)) && ((uVar4 & 1) == 0)) {
        (*(code *)PTR_setActiveItem_0054b0b8)(param_1,iVar5,0,1);
      }
      if (-1 < *(int *)(param_1 + 0xc0)) {
        return;
      }
    }
  }
  else if ((*(uint *)(param_1 + 0xe0) & 4) == 0) {
    UNRECOVERED_JUMPTABLE = *(code **)(*(int *)param_1 + 0x1b8);
    uVar1 = (*(code *)PTR_idAt_0054c384)(param_1 + 0xbc);
                    /* WARNING: Could not recover jumptable at 0x0037fa78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)(param_1,uVar1);
    return;
  }
  return;
}


/* ==== QMultiLineEdit::cursorPosition @ 00383868 ==== */

/* QMultiLineEdit::cursorPosition(int*, int*) const */

void __thiscall QMultiLineEdit::cursorPosition(QMultiLineEdit *this,int *param_1,int *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x0038387c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_getCursorPosition_0054f78c)();
  return;
}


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


/* ==== QMultiLineEdit::focusInEvent @ 00386cec ==== */

/* QMultiLineEdit::focusInEvent(QFocusEvent*) */

void QMultiLineEdit::focusInEvent(QFocusEvent *param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined *puVar5;
  undefined *puVar6;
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
  
  (*(code *)PTR_stopAutoScroll_00550ab0)();
  iVar4 = *(int *)(*(int *)(param_1 + 0x108) + 0x2a4);
  if (*(int *)(iVar4 + 0x24) < 0) {
    iVar2 = (*(code *)PTR_cursorFlashTime_0054ed34)();
    (*(code *)PTR_start_0054e8d0)(iVar4,iVar2 / 2,0);
  }
  puVar5 = PTR_updateCell_0055105c;
  param_1[0x100] = (QFocusEvent)0x1;
  (*(code *)puVar5)(param_1,*(undefined4 *)(param_1 + 0x118),0,0);
  puVar5 = PTR_PTR_0054867c;
  if ((param_1[0x10c] == (QFocusEvent)0x0) && (param_1[0x13c] != (QFocusEvent)0x0)) {
    iVar4 = *(int *)(PTR_PTR_0054867c + 0x4b04);
    if (iVar4 == 0) {
      (*(code *)PTR_QCString_0054ab24)
                (local_80,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d4);
      uVar3 = (*(code *)PTR_operator_new_00549ef4)(0x28);
      puVar6 = PTR_vtable_0054946c;
      (*(code *)PTR_QCopChannel_00548bd4)(uVar3,local_80,0,0);
      puVar1 = PTR__QGArray_0054a964;
      local_80[0] = puVar6 + 8;
      *(undefined4 *)(puVar5 + 0x4b04) = uVar3;
      (*(code *)puVar1)(local_80);
      iVar4 = *(int *)(puVar5 + 0x4b04);
    }
    else {
      puVar6 = PTR_vtable_0054946c;
    }
    (*(code *)PTR_connect_00550130)
              (iVar4,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4188,param_1,
               PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4158);
    (*(code *)PTR_QGArray_0054a59c)(local_68);
    puVar6 = puVar6 + 8;
    local_68[0] = puVar6;
    (*(code *)PTR_QGArray_0054f5a8)(local_88,local_68);
    local_88[0] = puVar6;
    (*(code *)PTR_QDataStream_0054f22c)(auStack_58,local_88,2);
    local_88[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_88);
    puVar5 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
    (*(code *)PTR_operator<<_0054e058)(auStack_58,(int)*(short *)(param_1 + 0x138));
    (*(code *)PTR_QCString_0054ab24)(local_90,puVar5 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_98,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4128);
    (*(code *)PTR_send_0054c12c)(local_90,local_98,local_68);
    local_98[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_98);
    local_90[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_90);
    (*(code *)PTR_QGArray_0054a59c)(local_60);
    local_60[0] = puVar6;
    (*(code *)PTR_QGArray_0054f5a8)(local_a0,local_60);
    local_a0[0] = puVar6;
    (*(code *)PTR_QDataStream_0054f22c)(auStack_40,local_a0,2);
    local_a0[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_a0);
    (*(code *)PTR_operator<<_0054e058)(auStack_40,(int)*(short *)(param_1 + 0x13a));
    (*(code *)PTR_QCString_0054ab24)(local_a8,puVar5 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_b0,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4108);
    (*(code *)PTR_send_0054c12c)(local_a8,local_b0,local_60);
    local_b0[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_b0);
    local_a8[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_a8);
    (*(code *)PTR__QDataStream_0054e60c)(auStack_40);
    local_60[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_60);
    (*(code *)PTR__QDataStream_0054e60c)(auStack_58);
    local_68[0] = puVar6;
    (*(code *)PTR__QGArray_0054a964)(local_68);
  }
  else {
    (*(code *)PTR_QCString_0054ab24)
              (local_70,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41d0);
    (*(code *)PTR_QCString_0054ab24)
              (local_78,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x41ac);
    (*(code *)PTR_send_0054e530)(local_70,local_78);
    puVar5 = PTR_vtable_0054946c + 8;
    local_78[0] = puVar5;
    (*(code *)PTR__QGArray_0054a964)(local_78);
    local_70[0] = puVar5;
    (*(code *)PTR__QGArray_0054a964)(local_70);
  }
  return;
}


/* ==== QMultiLineEdit::slotCursorPosChange @ 0038759c ==== */

/* QMultiLineEdit::slotCursorPosChange(int, int) */

void __thiscall QMultiLineEdit::slotCursorPosChange(QMultiLineEdit *this,int param_1,int param_2)

{
  bool bVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  int *piVar7;
  undefined1 local_80;
  undefined1 local_7f;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  undefined *local_64 [2];
  undefined *local_5c [2];
  undefined *local_54 [2];
  undefined *local_4c [2];
  undefined1 auStack_44 [28];
  
  if ((*(ushort *)(this + 0x13a) & 0x18) != 0) {
    (*(code *)PTR_text_00548fc4)(&local_6c,this);
    if ((local_6c == (int *)0x0) || (bVar1 = true, local_6c[1] != 0)) {
      (*(code *)PTR_text_00548fc4)(&local_70,this);
      iVar3 = *local_70;
      bVar1 = local_70[3] == 0;
      *local_70 = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (*(int **)PTR_shared_null_0054e894 == local_70) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
    }
    iVar3 = *local_6c;
    *local_6c = iVar3 + -1;
    if (iVar3 + -1 == 0) {
      if (local_6c == *(int **)PTR_shared_null_0054e894) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)(local_6c);
    }
    if (!bVar1) {
      puVar4 = (undefined4 *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(this + 0x104),param_2);
      puVar2 = PTR_vtable_0054946c;
      piVar7 = (int *)0x0;
      if (puVar4 != (undefined4 *)0x0) {
        piVar7 = (int *)*puVar4;
      }
      (*(code *)PTR_QGArray_0054a59c)(local_4c);
      puVar6 = puVar2 + 8;
      local_4c[0] = puVar6;
      (*(code *)PTR_QGArray_0054f5a8)(local_54,local_4c);
      local_54[0] = puVar6;
      (*(code *)PTR_QDataStream_0054f22c)(auStack_44,local_54,2);
      local_54[0] = puVar6;
      (*(code *)PTR__QGArray_0054a964)(local_54);
      if ((uint)param_1 < *(uint *)(*piVar7 + 0xc)) {
        puVar6 = (undefined *)(param_1 * 2 + *(int *)(*piVar7 + 4));
      }
      else {
        puVar6 = PTR_null_00550c74;
      }
      local_7f = puVar6[1];
      local_80 = *puVar6;
      (*(code *)PTR_QString_00550d64)(&local_74,&local_80);
      (*(code *)PTR_operator<<_005495ac)(auStack_44,&local_74);
      iVar3 = *local_74;
      *local_74 = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_74 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR_QString_0054a6ec)
                (&local_68,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x404c);
      if ((*(ushort *)(this + 0x13a) & 8) == 0) {
        (*(code *)PTR_QString_0054a6ec)
                  (&local_7c,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4038);
        (*(code *)PTR_operator___00550ff8)(&local_68,&local_7c);
        iVar3 = *local_7c + -1;
        *local_7c = iVar3;
      }
      else {
        (*(code *)PTR_QString_0054a6ec)
                  (&local_78,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x4044);
        (*(code *)PTR_operator___00550ff8)(&local_68,&local_78);
        iVar3 = *local_78 + -1;
        *local_78 = iVar3;
        local_7c = local_78;
      }
      if (iVar3 == 0) {
        if (local_7c == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      uVar5 = (*(code *)PTR_ascii_005510e8)(&local_68);
      (*(code *)PTR_QCString_0054ab24)(local_5c,uVar5);
      (*(code *)PTR_QCString_0054ab24)
                (local_64,PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x402c);
      (*(code *)PTR_send_0054c12c)(local_5c,local_64,local_4c);
      local_64[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_64);
      local_5c[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_5c);
      iVar3 = *local_68;
      *local_68 = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_68 == *(int **)PTR_shared_null_0054e894) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      (*(code *)PTR__QDataStream_0054e60c)(auStack_44);
      local_4c[0] = puVar2 + 8;
      (*(code *)PTR__QGArray_0054a964)(local_4c);
    }
  }
  return;
}


/* ==== xPosToCursorPos @ 00388ce0 ==== */

/* xPosToCursorPos(QString const&, QFontMetrics const&, int, int, int) */

uint xPosToCursorPos(QString *param_1,QFontMetrics *param_2,int param_3,int param_4,int param_5)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  undefined *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined1 local_2c;
  undefined1 local_2b;
  
  if (*(int *)(*(int *)param_1 + 0xc) == 0) {
    uVar11 = 0;
  }
  else {
    if (param_4 < param_3) {
      param_3 = param_4;
    }
    uVar11 = 0;
    if (0 < param_3) {
      puVar1 = *(undefined1 **)(*(int *)param_1 + 4);
      local_2b = puVar1[1];
      local_2c = *puVar1;
      iVar2 = (*(code *)PTR_leftBearing_0054cd3c)(param_2,&local_2c);
      if ((param_5 == 0x24) || (param_5 == 4)) {
        iVar2 = (*(code *)(PTR_LAB_00548744 + 0x7c5c))
                          (param_2,param_1,0,*(undefined4 *)(*(int *)param_1 + 0xc),param_5);
        iVar2 = (param_4 - iVar2) / 2;
      }
      else if (param_5 == 2) {
        iVar2 = (*(code *)(PTR_LAB_00548744 + 0x7c5c))
                          (param_2,param_1,0,*(undefined4 *)(*(int *)param_1 + 0xc),2);
        iVar2 = param_4 - iVar2;
      }
      else {
        iVar2 = -iVar2;
      }
      iVar3 = (*(code *)(PTR_LAB_00548744 + 0x3dd0))(param_2);
      iVar8 = *(int *)param_1;
      uVar7 = *(uint *)(iVar8 + 0xc);
      iVar5 = iVar2;
      if ((uVar7 == 0) || (param_3 <= iVar2)) {
        uVar10 = 0;
      }
      else {
        iVar9 = iVar2;
        uVar11 = 0;
        do {
          pcVar4 = (char *)(uVar11 * 2 + *(int *)(iVar8 + 4));
          if (((pcVar4[1] == '\t') && (*pcVar4 == '\0')) && (param_5 == 1)) {
            if (iVar3 == 0) {
              trap(0x1c00);
            }
            uVar7 = *(uint *)(iVar8 + 0xc);
            uVar10 = uVar11 + 1;
            iVar2 = iVar3 * (iVar9 / iVar3 + 1);
            iVar5 = iVar9;
            if (uVar7 <= uVar10) break;
          }
          else {
            if (uVar11 < *(uint *)(iVar8 + 0xc)) {
              puVar1 = (undefined1 *)(uVar11 * 2 + *(int *)(iVar8 + 4));
            }
            else {
              puVar1 = PTR_null_00550c74;
            }
            local_2d = puVar1[1];
            local_2e = *puVar1;
            iVar2 = (*(code *)PTR_width_0054f388)(param_2,&local_2e);
            iVar8 = *(int *)param_1;
            uVar10 = uVar11 + 1;
            uVar7 = *(uint *)(iVar8 + 0xc);
            iVar2 = iVar9 + iVar2;
            if (uVar7 <= uVar10) break;
          }
          uVar10 = uVar11 + 1;
          iVar9 = iVar2;
          uVar11 = uVar10;
        } while (iVar2 < param_3);
      }
      uVar11 = uVar10;
      if (param_3 < iVar2) {
        uVar11 = uVar10 - 1;
        if (param_4 < iVar2) {
          uVar11 = uVar10 - 1;
        }
        else {
          if (uVar11 < uVar7) {
            pcVar4 = (char *)(uVar11 * 2 + *(int *)(iVar8 + 4));
          }
          else {
            pcVar4 = PTR_null_00550c74;
          }
          if (((pcVar4[1] == '\t') && (*pcVar4 == '\0')) && (param_5 == 1)) {
            if ((iVar2 - iVar5) / 2 <= param_3 - iVar5) {
              return uVar10;
            }
          }
          else {
            if (uVar11 < *(uint *)(iVar8 + 0xc)) {
              puVar6 = (undefined *)(uVar11 * 2 + *(int *)(iVar8 + 4));
            }
            else {
              puVar6 = PTR_null_00550c74;
            }
            local_2f = puVar6[1];
            local_30 = *puVar6;
            iVar5 = (*(code *)PTR_width_0054f388)(param_2,&local_30);
            if (iVar2 - param_3 <= iVar5 / 2) {
              return uVar10;
            }
          }
        }
      }
    }
  }
  return uVar11;
}


/* ==== QMultiLineEdit::setCursorPosition @ 0038ca8c ==== */

/* QMultiLineEdit::setCursorPosition(int, int, bool) */

void __thiscall
QMultiLineEdit::setCursorPosition(QMultiLineEdit *this,int param_1,int param_2,bool param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  code *pcVar7;
  
  if ((!param_3) || (iVar2 = (*(code *)PTR_hasMarkedText_005505e4)(), iVar2 != 0)) {
    iVar6 = *(int *)(this + 0x118);
    iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
    if (param_1 < iVar2 + -1) goto LAB_0038cb00;
LAB_0038ccc8:
    iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
    if (iVar2 < 2) goto LAB_0038cb08;
  }
  else {
    *(undefined4 *)(this + 0x11c) = *(undefined4 *)(this + 0x114);
    iVar6 = *(int *)(this + 0x118);
    pcVar7 = *(code **)**(undefined4 **)(this + 0x104);
    *(int *)(this + 0x120) = iVar6;
    iVar2 = (*pcVar7)();
    if (iVar2 + -1 <= param_1) goto LAB_0038ccc8;
LAB_0038cb00:
    if (param_1 < 1) {
LAB_0038cb08:
      param_1 = 0;
      goto LAB_0038cb10;
    }
  }
  iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
  if (iVar2 + -1 <= param_1) {
    iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
    param_1 = iVar2 + -1;
  }
LAB_0038cb10:
  puVar1 = PTR_locate_0054b508;
  *(int *)(this + 0x118) = param_1;
  puVar3 = (undefined4 *)(*(code *)puVar1)(*(undefined4 *)(this + 0x104),param_1);
  piVar4 = (int *)0x0;
  if (puVar3 != (undefined4 *)0x0) {
    piVar4 = (int *)*puVar3;
  }
  iVar2 = param_2;
  if (*(int *)(*piVar4 + 0xc) <= param_2) {
    puVar3 = (undefined4 *)
             (*(code *)PTR_locate_0054b508)
                       (*(undefined4 *)(this + 0x104),*(undefined4 *)(this + 0x118));
    piVar4 = (int *)0x0;
    if (puVar3 != (undefined4 *)0x0) {
      piVar4 = (int *)*puVar3;
    }
    iVar2 = *(int *)(*piVar4 + 0xc);
  }
  if (iVar2 < 1) {
    param_2 = 0;
  }
  else {
    puVar3 = (undefined4 *)
             (*(code *)PTR_locate_0054b508)
                       (*(undefined4 *)(this + 0x104),*(undefined4 *)(this + 0x118));
    piVar4 = (int *)0x0;
    if (puVar3 != (undefined4 *)0x0) {
      piVar4 = (int *)*puVar3;
    }
    if (*(int *)(*piVar4 + 0xc) <= param_2) {
      puVar3 = (undefined4 *)
               (*(code *)PTR_locate_0054b508)
                         (*(undefined4 *)(this + 0x104),*(undefined4 *)(this + 0x118));
      piVar4 = (int *)0x0;
      if (puVar3 != (undefined4 *)0x0) {
        piVar4 = (int *)*puVar3;
      }
      param_2 = *(int *)(*piVar4 + 0xc);
    }
  }
  puVar1 = PTR_makeVisible_00550c7c;
  *(int *)(this + 0x114) = param_2;
  *(undefined4 *)(this + 300) = 0;
  (*(code *)puVar1)(this);
  if (!param_3) {
    (*(code *)PTR_updateCell_0055105c)(this,iVar6,0,0);
                    /* WARNING: Could not recover jumptable at 0x0038cc70. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_turnMark_00549e5c)(this,0);
    return;
  }
  (*(code *)PTR_newMark_00551dc4)
            (this,*(undefined4 *)(this + 0x114),*(undefined4 *)(this + 0x118),0);
  iVar5 = *(int *)(this + 0x118);
  iVar2 = iVar5;
  if (iVar6 <= iVar5) {
    iVar2 = iVar6;
  }
  if (iVar6 < iVar5) {
    if (iVar2 <= iVar5) goto LAB_0038cbf0;
  }
  else {
    while (iVar2 <= iVar6) {
LAB_0038cbf0:
      while( true ) {
        (*(code *)PTR_updateCell_0055105c)(this,iVar2,0,0);
        iVar2 = iVar2 + 1;
        if (*(int *)(this + 0x118) <= iVar6) break;
        if (*(int *)(this + 0x118) < iVar2) {
          return;
        }
      }
    }
  }
  return;
}


/* ==== QMultiLineEdit::pixelPosToCursorPos @ 0038f740 ==== */

/* QMultiLineEdit::pixelPosToCursorPos(QPoint, int*, int*) const */

void QMultiLineEdit::pixelPosToCursorPos
               (int param_1,int param_2,int param_3,int *param_4,int *param_5)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *local_38;
  undefined1 auStack_34 [4];
  undefined1 auStack_30 [16];
  
  iVar2 = (*(code *)PTR_findRow_00548a94)(param_1,param_3);
  *param_5 = iVar2;
  if (iVar2 < 0) {
    if (param_3 < *(short *)(param_1 + 0xb0)) {
      *param_5 = *(int *)(param_1 + 0xd0);
    }
    else {
      iVar2 = (*(code *)PTR_lastRowVisible_0054d784)(param_1);
      param_2 = (int)*(short *)(param_1 + 0xda);
      *param_5 = iVar2;
    }
  }
  iVar2 = (**(code **)**(undefined4 **)(param_1 + 0x104))();
  iVar4 = *param_5;
  if (iVar2 + -1 < iVar4) {
    iVar4 = (**(code **)**(undefined4 **)(param_1 + 0x104))();
    iVar4 = iVar4 + -1;
  }
  puVar1 = PTR_QFont_0054a37c;
  *param_5 = iVar4;
  (*(code *)puVar1)(auStack_34,param_1 + 0x68);
  (*(code *)PTR_QFontMetrics_00550b7c)(auStack_30,auStack_34);
  (*(code *)PTR__QFont_0054bc80)(auStack_34);
  (*(code *)PTR_stringShown_00548d58)(&local_38,param_1,*param_5);
  iVar2 = *(int *)(param_1 + 0x108);
  iVar2 = (*(code *)(PTR_LAB_00548748 + -0x7320))
                    (&local_38,auStack_30,
                     (param_2 - *(int *)(iVar2 + 0x30)) + *(int *)(param_1 + 0xc4),
                     ((int)*(short *)(param_1 + 0xda) + *(int *)(iVar2 + 0x30) * -2) -
                     *(int *)(iVar2 + 0x34),*(undefined4 *)(iVar2 + 0x10));
  *param_4 = iVar2;
  iVar2 = *local_38;
  *local_38 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_38 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  piVar3 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(param_1 + 0x104),*param_5);
  if ((((piVar3 != (int *)0x0) && (piVar3 = (int *)*piVar3, piVar3 != (int *)0x0)) &&
      ((char)piVar3[2] == '\0')) &&
     ((iVar2 = *param_4, iVar2 == *(int *)(*piVar3 + 0xc) && (0 < iVar2)))) {
    *param_4 = iVar2 + -1;
  }
  (*(code *)PTR__QFontMetrics_0054e714)(auStack_30);
  return;
}


/* ==== QPopupMenu::focusInEvent @ 00396a68 ==== */

/* QPopupMenu::focusInEvent(QFocusEvent*) */

void QPopupMenu::focusInEvent(QFocusEvent *param_1)

{
  return;
}


/* ==== QPushButton::focusInEvent @ 0039f714 ==== */

/* QPushButton::focusInEvent(QFocusEvent*) */

void QPushButton::focusInEvent(QFocusEvent *param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((*(uint *)(param_1 + 0xac) & 1) == 0) {
    uVar1 = (*(code *)PTR_topLevelWidget_0054aa64)(param_1,1);
    iVar2 = (*(code *)PTR_inherits_0054b0e0)(uVar1,PTR_LAB_0054868c + 0x20cc);
    if (iVar2 != 0) {
      uVar1 = (*(code *)PTR_topLevelWidget_0054aa64)(param_1);
      (*(code *)PTR_hideDefault_00549610)(uVar1);
                    /* WARNING: Could not recover jumptable at 0x0039f804. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_focusInEvent_0054f738)(param_1);
      return;
    }
  }
  else {
    (**(code **)(*(int *)param_1 + 0x1c8))();
  }
                    /* WARNING: Could not recover jumptable at 0x0039f788. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_focusInEvent_0054f738)(param_1);
  return;
}


/* ==== QRadioButton::focusInEvent @ 003a183c ==== */

/* QRadioButton::focusInEvent(QFocusEvent*) */

void QRadioButton::focusInEvent(QFocusEvent *param_1)

{
  (*(code *)PTR_focusInEvent_0054f738)();
  return;
}


/* ==== QSlider::focusInEvent @ 003acd6c ==== */

/* QSlider::focusInEvent(QFocusEvent*) */

void QSlider::focusInEvent(QFocusEvent *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003acd80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_focusInEvent_0054f5d8)();
  return;
}


/* ==== QTabBar::focusInEvent @ 003b74b4 ==== */

/* QTabBar::focusInEvent(QFocusEvent*) */

void QTabBar::focusInEvent(QFocusEvent *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_1a8 [4];
  undefined1 auStack_1a4 [12];
  undefined1 auStack_198 [12];
  undefined1 auStack_18c [12];
  int local_180;
  int local_17c;
  int local_178;
  int local_174;
  undefined1 auStack_170 [12];
  int local_164;
  undefined1 auStack_160 [12];
  int local_154;
  undefined1 auStack_150 [264];
  int local_48;
  int local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  
  iVar1 = (*(code *)PTR_first_005514c0)(*(undefined4 *)(param_1 + 0x9c));
  local_40 = auStack_160;
  if (iVar1 != 0) {
    local_34 = auStack_1a8;
    local_3c = auStack_170;
    local_30 = auStack_198;
    local_38 = auStack_1a4;
    do {
      while (*(int *)(iVar1 + 0x1c) == *(int *)(*(int *)(param_1 + 0xa4) + 4)) {
        (*(code *)PTR_QPainter_00551be4)(auStack_150);
        (*(code *)PTR_begin_0054dd3c)(auStack_150,param_1 + 0x24);
        local_44 = *(int *)(iVar1 + 0x14);
        local_48 = *(int *)(iVar1 + 0x10);
        iVar8 = *(int *)(iVar1 + 0xc);
        iVar7 = *(int *)(iVar1 + 8);
        (*(code *)PTR_QFont_0054a37c)(local_34,param_1 + 0x68);
        (*(code *)PTR_setFont_00551cb0)(auStack_150,local_34);
        (*(code *)PTR__QFont_0054bc80)(local_34);
        if (*(int *)(iVar1 + 0x20) == 0) {
          iVar5 = 0;
          iVar6 = 0;
        }
        else {
          (*(code *)PTR_pixmap_0054e750)(local_40,*(int *)(iVar1 + 0x20),1,0);
          iVar5 = *(int *)(local_154 + 4);
          (*(code *)PTR__QPixmap_00551cf4)(local_40);
          (*(code *)PTR_pixmap_0054e750)(local_3c,*(undefined4 *)(iVar1 + 0x20),1,0);
          iVar6 = *(int *)(local_164 + 8);
          (*(code *)PTR__QPixmap_00551cf4)(local_3c);
          if (*(int *)(*(int *)(iVar1 + 4) + 0xc) != 0) {
            iVar5 = iVar5 + 2;
          }
        }
        (*(code *)PTR_fontMetrics_0054b0d8)(auStack_18c,auStack_150);
        iVar2 = (*(code *)PTR_width_0054c1e4)(auStack_18c,iVar1 + 4,0xffffffff);
        uVar3 = (*(code *)PTR_style_0054c3f8)(param_1);
        iVar4 = (*(code *)PTR_pixelMetric_005510d8)(uVar3,0xd);
        iVar4 = iVar4 + iVar5 + iVar2 + 4;
        (*(code *)PTR__QFontMetrics_0054e714)(auStack_18c);
        (*(code *)PTR_fontMetrics_0054b0d8)(local_30,auStack_150);
        iVar5 = (*(code *)PTR_height_00549848)(local_30);
        if (iVar6 < iVar5 + 4) {
          (*(code *)PTR_fontMetrics_0054b0d8)(local_38,auStack_150);
          iVar6 = (*(code *)PTR_height_00549848)(local_38);
          iVar6 = iVar6 + 4;
          (*(code *)PTR__QFontMetrics_0054e714)(local_38);
        }
        (*(code *)PTR__QFontMetrics_0054e714)(local_30);
        local_180 = iVar7 + (((local_48 - iVar7) + 1) - iVar4) / 2;
        local_17c = iVar8 + (((local_44 - iVar8) + 1) - iVar6) / 2;
        local_178 = iVar4 + local_180 + -1;
        local_174 = iVar6 + local_17c + -1;
        (**(code **)(*(int *)param_1 + 0x1b4))(param_1,auStack_150,&local_180,iVar1,1);
        (*(code *)PTR_end_005489c0)(auStack_150);
        (*(code *)PTR__QPainter_00551ed0)(auStack_150);
        iVar1 = (*(code *)PTR_next_0054dc64)(*(undefined4 *)(param_1 + 0x9c));
        if (iVar1 == 0) {
          return;
        }
      }
      iVar1 = (*(code *)PTR_next_0054dc64)(*(undefined4 *)(param_1 + 0x9c));
    } while (iVar1 != 0);
  }
  return;
}


/* ==== QTextView::focusInEvent @ 003c2010 ==== */

/* QTextView::focusInEvent(QFocusEvent*) */

void QTextView::focusInEvent(QFocusEvent *param_1)

{
  (**(code **)(*(int *)param_1 + 0x18c))
            (param_1,((*(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x4c)) + 1) / 2,0,1,
             (*(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50)) + 1,0);
  return;
}


/* ==== QWellArray::focusInEvent @ 003ed50c ==== */

/* QWellArray::focusInEvent(QFocusEvent*) */

void QWellArray::focusInEvent(QFocusEvent *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003ed524. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_updateCell_0055105c)
            (param_1,*(undefined4 *)(param_1 + 0x100),*(undefined4 *)(param_1 + 0x104),1);
  return;
}


/* ==== QIconView::focusInEvent @ 003fda80 ==== */

/* QIconView::focusInEvent(QFocusEvent*) */

void QIconView::focusInEvent(QFocusEvent *param_1)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(param_1 + 0xc0);
  *(undefined1 *)(piVar3 + 3) = 0;
  if (piVar3[5] != 0) {
                    /* WARNING: Could not recover jumptable at 0x003fdac4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)param_1 + 0x23c))();
    return;
  }
  if (*piVar3 != 0) {
    iVar2 = (*(code *)PTR_reason_0054e6f0)(param_1,0);
    puVar1 = PTR_currentChanged_00551f68;
    if (iVar2 != 0) {
      (*(undefined4 **)(param_1 + 0xc0))[5] = **(undefined4 **)(param_1 + 0xc0);
      (*(code *)puVar1)(param_1);
                    /* WARNING: Could not recover jumptable at 0x003fdb3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(int *)param_1 + 0x23c))
                (param_1,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x14));
      return;
    }
  }
  return;
}


/* ==== QTable::focusInEvent @ 00432e10 ==== */

/* QTable::focusInEvent(QFocusEvent*) */

void QTable::focusInEvent(QFocusEvent *param_1)

{
  return;
}

