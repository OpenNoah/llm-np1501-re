
/* ==== QWSMouseHandlerPrivate::className @ 0021b9f8 ==== */

/* QWSMouseHandlerPrivate::className() const */

undefined * QWSMouseHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2d80;
}


/* ==== QWSMouseHandlerPrivate::tr @ 0021c4e4 ==== */

/* QWSMouseHandlerPrivate::tr(char const*, char const*) */

char * QWSMouseHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d80,param_2);
  return param_1;
}


/* ==== QWSMouseHandlerPrivate::tr @ 0021c540 ==== */

/* QWSMouseHandlerPrivate::tr(char const*) */

QWSMouseHandlerPrivate * __thiscall
QWSMouseHandlerPrivate::tr(QWSMouseHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d80,param_1,0);
  return this;
}


/* ==== QWSMouseHandlerPrivate::staticMetaObject @ 0021c9fc ==== */

/* QWSMouseHandlerPrivate::staticMetaObject() */

int QWSMouseHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_00550cb8;
  if (*(int *)PTR_metaObj_00550cb8 == 0) {
    (*(code *)PTR_staticMetaObject_0054ac04)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20f8);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20fc);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2d80,puVar1 + 0x2430,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00550cb8;
}


/* ==== QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate @ 0021d398 ==== */

/* QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate() */

void __thiscall QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate(QWSMouseHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_tcflush_0054aa0c;
  *(undefined **)this = PTR_vtable_0054dc18 + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24),0);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(this + 0x24));
  }
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x0021d424. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate @ 0021d42c ==== */

/* QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate() */

void __thiscall QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate(QWSMouseHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_tcflush_0054aa0c;
  *(undefined **)this = PTR_vtable_0054dc18 + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24),0);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d4a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate @ 0021d4ac ==== */

/* QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate() */

void __thiscall QWSMouseHandlerPrivate::~QWSMouseHandlerPrivate(QWSMouseHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_tcflush_0054aa0c;
  *(undefined **)this = PTR_vtable_0054dc18 + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24),0);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d524. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QWSMouseHandlerPrivate::handleMouseData @ 0021d814 ==== */

/* QWSMouseHandlerPrivate::handleMouseData() */

void __thiscall QWSMouseHandlerPrivate::handleMouseData(QWSMouseHandlerPrivate *this)

{
  QWSMouseHandlerPrivate QVar1;
  undefined *puVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  QWSMouseHandlerPrivate *pQVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  puVar2 = PTR_UINT_005486a0;
  iVar9 = *(int *)(this + 0xac);
  iVar10 = *(int *)(this + 0x28);
  iVar13 = 0;
  if (*(int *)(PTR_UINT_005486a0 + iVar9 * 4 + 0x3160) <= iVar10) {
    piVar12 = *(int **)(PTR_PTR_00548684 + 0x2108);
    iVar15 = 0;
    iVar14 = 0;
    do {
      puVar3 = PTR_LAB_005486f0;
      pQVar8 = this + iVar13 + 0x2c;
      if (iVar9 == 3) {
        QVar1 = *pQVar8;
        uVar5 = (uint)(char)((byte)(((byte)QVar1 & 3) << 6) | (byte)pQVar8[1] & 0x3f);
        uVar6 = -(int)(char)((byte)(((byte)QVar1 & 0xc) << 4) | (byte)pQVar8[2] & 0x3f);
        uVar11 = (byte)QVar1 >> 5 & 1;
joined_r0x0021daac:
        uVar4 = uVar5;
        if ((int)uVar5 < 0) {
          uVar4 = -uVar5;
        }
        if ((int)uVar4 < 6) {
          uVar4 = uVar6;
          if ((int)uVar6 < 0) {
            uVar4 = -uVar6;
          }
          if (5 < (int)uVar4) goto LAB_0021d9b8;
          uVar4 = *(uint *)(this + 0xb0);
        }
        else {
LAB_0021d9b8:
          uVar4 = *(uint *)(this + 0xb0);
          uVar5 = uVar5 * 2;
          uVar6 = uVar6 * 2;
        }
        iVar14 = iVar14 + uVar6;
        iVar15 = iVar15 + uVar5;
        if (uVar11 == uVar4) {
          bVar7 = true;
        }
        else {
          *piVar12 = *piVar12 + iVar15;
          piVar12[1] = piVar12[1] - iVar14;
          (*(code *)(puVar3 + -0x4780))(piVar12);
          (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar12,uVar11);
          iVar9 = *(int *)(this + 0xac);
          iVar10 = *(int *)(this + 0x28);
          iVar15 = 0;
          bVar7 = false;
          iVar14 = 0;
          *(uint *)(this + 0xb0) = uVar11;
        }
      }
      else {
        if (iVar9 < 4) {
          if (0 < iVar9) {
            QVar1 = *pQVar8;
            uVar11 = (byte)QVar1 & 1;
            if ((iVar9 != 1) || ((byte)QVar1 >> 6 == 0)) {
              if (((byte)QVar1 & 0x10) == 0) {
                uVar5 = (uint)(byte)pQVar8[1];
              }
              else {
                uVar5 = (byte)pQVar8[1] - 0x100;
              }
              if (((byte)QVar1 & 0x20) == 0) {
                uVar6 = (uint)(byte)pQVar8[2];
              }
              else {
                uVar6 = (byte)pQVar8[2] - 0x100;
              }
              goto joined_r0x0021daac;
            }
            bVar7 = false;
            goto LAB_0021d92c;
          }
        }
        else if (iVar9 == 6) {
          uVar6 = (uint)(char)pQVar8[2];
          uVar5 = (uint)(char)pQVar8[1];
          uVar11 = ((byte)*pQVar8 >> 2 ^ 1) & 1;
          goto joined_r0x0021daac;
        }
        (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x2e94);
        iVar9 = *(int *)(this + 0xac);
        iVar10 = *(int *)(this + 0x28);
        uVar11 = 0;
        bVar7 = false;
      }
LAB_0021d92c:
      puVar3 = PTR_LAB_005486f0;
      iVar13 = iVar13 + *(int *)(puVar2 + iVar9 * 4 + 0x3160);
    } while (*(int *)(puVar2 + iVar9 * 4 + 0x3160) <= iVar10 - iVar13);
    if (bVar7) {
      *piVar12 = *piVar12 + iVar15;
      piVar12[1] = piVar12[1] - iVar14;
      (*(code *)(puVar3 + -0x4780))(piVar12);
      (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar12,uVar11);
      iVar10 = *(int *)(this + 0x28) - iVar13;
      goto LAB_0021d960;
    }
  }
  iVar10 = iVar10 - iVar13;
LAB_0021d960:
  if (0 < iVar10) {
    pQVar8 = this + iVar13 + 0x2c;
    iVar9 = 0;
    do {
      iVar13 = iVar9 + 1;
      this[iVar9 + 0x2c] = *pQVar8;
      pQVar8 = pQVar8 + 1;
      iVar9 = iVar13;
    } while (iVar10 != iVar13);
  }
  *(int *)(this + 0x28) = iVar10;
  return;
}


/* ==== QWSMouseHandlerPrivate::readMouseData @ 0021db5c ==== */

/* QWSMouseHandlerPrivate::readMouseData() */

void __thiscall QWSMouseHandlerPrivate::readMouseData(QWSMouseHandlerPrivate *this)

{
  int iVar1;
  
  if (*(int *)(this + 0xac) == 6) {
    iVar1 = *(int *)(this + 0x28);
    while (2 < 0x80 - iVar1) {
      iVar1 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(this + 0x24),this + iVar1 + 0x2c,3);
      if (iVar1 != 3) {
                    /* WARNING: Could not recover jumptable at 0x0021dc74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)PTR_handleMouseData_0054f184)(this);
        return;
      }
      iVar1 = *(int *)(this + 0x28) + 3;
      *(int *)(this + 0x28) = iVar1;
    }
  }
  else {
    iVar1 = *(int *)(this + 0x28);
    while (iVar1 = (*(code *)PTR_read_00548bd0)
                             (*(undefined4 *)(this + 0x24),this + iVar1 + 0x2c,0x80 - iVar1),
          0 < iVar1) {
      iVar1 = *(int *)(this + 0x28) + iVar1;
      *(int *)(this + 0x28) = iVar1;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x0021dbf0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_handleMouseData_0054f184)(this);
  return;
}


/* ==== QWSMouseHandlerPrivate::initMetaObject @ 0021edcc ==== */

/* QWSMouseHandlerPrivate::initMetaObject() */

void QWSMouseHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00550cb8 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054e01c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2430), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2d80,puVar1 + 0x2430);
  }
                    /* WARNING: Could not recover jumptable at 0x0021ee58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054bd24)();
  return;
}


/* ==== QWSMouseHandlerPrivate::QWSMouseHandlerPrivate @ 002207e0 ==== */

/* QWSMouseHandlerPrivate::QWSMouseHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QWSMouseHandlerPrivate::QWSMouseHandlerPrivate
          (QWSMouseHandlerPrivate *this,undefined4 param_2,int *param_3)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  undefined1 local_c8;
  undefined1 local_c7 [3];
  undefined *local_c4;
  int local_c0;
  undefined *local_bc;
  int local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined1 local_a4;
  undefined1 local_9f;
  undefined1 local_9e;
  undefined1 auStack_80 [104];
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  iVar5 = *(int *)(*param_3 + 0xc);
  *(undefined **)this = PTR_vtable_0054dc18 + 8;
  *(undefined4 *)(this + 0xac) = param_2;
  if (iVar5 == 0) {
    (*(code *)PTR_operator__005499f0)(param_3,PTR_UINT_005486a0 + 0x2fcc);
  }
  puVar1 = PTR_local8Bit_00552084;
  *(undefined4 *)(this + 0x24) = 0xffffffff;
  *(undefined4 *)(this + 0xb0) = 0xffffffff;
  (*(code *)puVar1)(&local_bc,param_3);
  uVar2 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_b8 + 4),0x82);
  puVar1 = PTR__QGArray_0054a964;
  puVar6 = PTR_vtable_0054946c + 8;
  *(undefined4 *)(this + 0x24) = uVar2;
  local_bc = puVar6;
  (*(code *)puVar1)(&local_bc);
  if (*(int *)(this + 0x24) < 0) {
    (*(code *)PTR_local8Bit_00552084)(&local_c4,param_3);
    uVar2 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_c0 + 4),0x80);
    puVar1 = PTR__QGArray_0054a964;
    *(undefined4 *)(this + 0x24) = uVar2;
    local_c4 = puVar6;
    (*(code *)puVar1)(&local_c4);
    if (*(int *)(this + 0x24) < 0) {
      uVar2 = (*(code *)PTR_ascii_005510e8)(param_3);
      puVar3 = (undefined4 *)(*(code *)PTR___errno_location_0054f30c)();
      uVar4 = (*(code *)PTR_strerror_0054fa88)(*puVar3);
      (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1c70,uVar2,uVar4);
    }
  }
  else {
    (*(code *)PTR_tcflush_0054aa0c)(*(int *)(this + 0x24),0);
    iVar5 = *(int *)(this + 0xac);
    if (iVar5 == 2) {
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x3154,6);
      (*(code *)PTR_usleep_00551c64)(50000);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x314c,7);
    }
    else if (iVar5 < 3) {
      if (iVar5 != 1) {
LAB_00220908:
        (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x2d54);
        (*(code *)PTR_exit_0054a870)(1);
        return;
      }
      (*(code *)PTR_write_00550938)
                (*(undefined4 *)(this + 0x24),
                 PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d8,1);
      (*(code *)PTR_usleep_00551c64)(50000);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x2d4c,5);
      local_c8 = PTR_UINT_005486a0[0x315c];
      local_c7[0] = PTR_UINT_005486a0[0x315d];
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),&local_c8,1);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),local_c7,1);
    }
    else if (iVar5 == 3) {
      (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(this + 0x24),&local_b4);
      local_b4 = 5;
      local_9f = 1;
      local_ac = 0xca9;
      local_b0 = 0;
      local_a8 = 0;
      local_a4 = 0;
      local_9e = 0;
      (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(this + 0x24),0x5410,&local_b4);
    }
    else {
      if (iVar5 != 6) goto LAB_00220908;
      (*(code *)PTR_usleep_00551c64)(50000);
    }
    (*(code *)PTR_usleep_00551c64)(50000);
    (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 0x24),0);
    (*(code *)PTR_usleep_00551c64)(50000);
    (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 0x24),0);
    do {
      iVar5 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(this + 0x24),auStack_80,100);
      puVar1 = PTR_operator_new_00549ef4;
    } while (0 < iVar5);
    *(undefined4 *)(this + 0x28) = 0;
    uVar2 = (*(code *)puVar1)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)(uVar2,*(undefined4 *)(this + 0x24),0,this,0);
    (*(code *)PTR_connect_00550130)
              (uVar2,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x2f68);
  }
  return;
}


/* ==== QWSMouseHandlerPrivate::QWSMouseHandlerPrivate @ 00220c5c ==== */

/* QWSMouseHandlerPrivate::QWSMouseHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QWSMouseHandlerPrivate::QWSMouseHandlerPrivate
          (QWSMouseHandlerPrivate *this,undefined4 param_2,int *param_3)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  undefined1 local_c8;
  undefined1 local_c7 [3];
  undefined *local_c4;
  int local_c0;
  undefined *local_bc;
  int local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined1 local_a4;
  undefined1 local_9f;
  undefined1 local_9e;
  undefined1 auStack_80 [104];
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  iVar5 = *(int *)(*param_3 + 0xc);
  *(undefined **)this = PTR_vtable_0054dc18 + 8;
  *(undefined4 *)(this + 0xac) = param_2;
  if (iVar5 == 0) {
    (*(code *)PTR_operator__005499f0)(param_3,PTR_UINT_005486a0 + 0x2fcc);
  }
  puVar1 = PTR_local8Bit_00552084;
  *(undefined4 *)(this + 0x24) = 0xffffffff;
  *(undefined4 *)(this + 0xb0) = 0xffffffff;
  (*(code *)puVar1)(&local_bc,param_3);
  uVar2 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_b8 + 4),0x82);
  puVar1 = PTR__QGArray_0054a964;
  puVar6 = PTR_vtable_0054946c + 8;
  *(undefined4 *)(this + 0x24) = uVar2;
  local_bc = puVar6;
  (*(code *)puVar1)(&local_bc);
  if (*(int *)(this + 0x24) < 0) {
    (*(code *)PTR_local8Bit_00552084)(&local_c4,param_3);
    uVar2 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_c0 + 4),0x80);
    puVar1 = PTR__QGArray_0054a964;
    *(undefined4 *)(this + 0x24) = uVar2;
    local_c4 = puVar6;
    (*(code *)puVar1)(&local_c4);
    if (*(int *)(this + 0x24) < 0) {
      uVar2 = (*(code *)PTR_ascii_005510e8)(param_3);
      puVar3 = (undefined4 *)(*(code *)PTR___errno_location_0054f30c)();
      uVar4 = (*(code *)PTR_strerror_0054fa88)(*puVar3);
      (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1c70,uVar2,uVar4);
    }
  }
  else {
    (*(code *)PTR_tcflush_0054aa0c)(*(int *)(this + 0x24),0);
    iVar5 = *(int *)(this + 0xac);
    if (iVar5 == 2) {
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x3154,6);
      (*(code *)PTR_usleep_00551c64)(50000);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x314c,7);
    }
    else if (iVar5 < 3) {
      if (iVar5 != 1) {
LAB_00220d84:
        (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x2d54);
        (*(code *)PTR_exit_0054a870)(1);
        return;
      }
      (*(code *)PTR_write_00550938)
                (*(undefined4 *)(this + 0x24),
                 PTR_s_________ddhhhhd_b________004efff8_8_00548690 + -0x35d8,1);
      (*(code *)PTR_usleep_00551c64)(50000);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),PTR_UINT_005486a0 + 0x2d4c,5);
      local_c8 = PTR_UINT_005486a0[0x315c];
      local_c7[0] = PTR_UINT_005486a0[0x315d];
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),&local_c8,1);
      (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 0x24),local_c7,1);
    }
    else if (iVar5 == 3) {
      (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(this + 0x24),&local_b4);
      local_b4 = 5;
      local_9f = 1;
      local_ac = 0xca9;
      local_b0 = 0;
      local_a8 = 0;
      local_a4 = 0;
      local_9e = 0;
      (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(this + 0x24),0x5410,&local_b4);
    }
    else {
      if (iVar5 != 6) goto LAB_00220d84;
      (*(code *)PTR_usleep_00551c64)(50000);
    }
    (*(code *)PTR_usleep_00551c64)(50000);
    (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 0x24),0);
    (*(code *)PTR_usleep_00551c64)(50000);
    (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 0x24),0);
    do {
      iVar5 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(this + 0x24),auStack_80,100);
      puVar1 = PTR_operator_new_00549ef4;
    } while (0 < iVar5);
    *(undefined4 *)(this + 0x28) = 0;
    uVar2 = (*(code *)puVar1)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)(uVar2,*(undefined4 *)(this + 0x24),0,this,0);
    (*(code *)PTR_connect_00550130)
              (uVar2,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x2f68);
  }
  return;
}


/* ==== QWSMouseHandlerPrivate::metaObject @ 00222b38 ==== */

/* QWSMouseHandlerPrivate::metaObject() const */

void QWSMouseHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054bd24)();
  return;
}

