
/* ==== QNP1000TPanelHandlerPrivate::className @ 0021ba28 ==== */

/* QNP1000TPanelHandlerPrivate::className() const */

undefined * QNP1000TPanelHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2db0;
}


/* ==== QNP1000TPanelHandlerPrivate::staticMetaObject @ 0021bd28 ==== */

/* QNP1000TPanelHandlerPrivate::staticMetaObject() */

int QNP1000TPanelHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_00549dc4;
  if (*(int *)PTR_metaObj_00549dc4 == 0) {
    (*(code *)PTR_staticMetaObject_0054940c)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20e0);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20e4);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2db0,puVar1 + 0x2440,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00549dc4;
}


/* ==== QNP1000TPanelHandlerPrivate::tr @ 0021c374 ==== */

/* QNP1000TPanelHandlerPrivate::tr(char const*, char const*) */

char * QNP1000TPanelHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2db0,param_2);
  return param_1;
}


/* ==== QNP1000TPanelHandlerPrivate::tr @ 0021c3d0 ==== */

/* QNP1000TPanelHandlerPrivate::tr(char const*) */

QNP1000TPanelHandlerPrivate * __thiscall
QNP1000TPanelHandlerPrivate::tr(QNP1000TPanelHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2db0,param_1,0);
  return this;
}


/* ==== QNP1000TPanelHandlerPrivate::readMouseData @ 0021dd64 ==== */

/* QNP1000TPanelHandlerPrivate::readMouseData() */

void __thiscall QNP1000TPanelHandlerPrivate::readMouseData(QNP1000TPanelHandlerPrivate *this)

{
  QNP1000TPanelHandlerPrivate QVar1;
  ushort uVar2;
  undefined *puVar3;
  uint *puVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  QNP1000TPanelHandlerPrivate *pQVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  int local_38;
  int local_34;
  QNP1000TPanelHandlerPrivate *local_30;
  QNP1000TPanelHandlerPrivate *local_2c;
  
  if (*(int *)PTR_qt_screen_0054fc1c != 0) {
    iVar6 = *(int *)(this + 0x88);
    do {
      iVar6 = (*(code *)PTR_read_00548bd0)
                        (*(undefined4 *)(this + 0x58),this + iVar6 + 0x8c,0x800 - iVar6);
      if (iVar6 < 1) {
        iVar6 = *(int *)(this + 0x88);
        if (iVar6 < 10) {
          iVar15 = 0;
          iVar8 = iVar6;
          goto LAB_0021e080;
        }
        break;
      }
      iVar6 = iVar6 + *(int *)(this + 0x88);
      *(int *)(this + 0x88) = iVar6;
    } while (iVar6 < 0x800);
    local_30 = this + 100;
    piVar14 = *(int **)(PTR_PTR_00548684 + 0x2108);
    local_2c = this + 0x5c;
    pQVar12 = this + 0x92;
    iVar15 = 0;
    do {
      if (*(short *)pQVar12 == 0) {
        *(undefined4 *)(this + 0x78) = 0;
        *(undefined4 *)(this + 0x7c) = 0;
        *(undefined4 *)(this + 0x80) = 0;
        *(undefined4 *)(this + 0x84) = 0;
        *(undefined4 *)(this + 0x68) = 0;
        *(undefined4 *)(this + 100) = 0;
        if (this[0x6c] != (QNP1000TPanelHandlerPrivate)0x0) {
          (*(code *)PTR_mouseChanged_0054a3b0)(this,this + 0x5c,0);
          iVar6 = *(int *)(this + 0x88);
          *(undefined4 *)(this + 0x5c) = 0xffffff9c;
          *(undefined4 *)(this + 0x60) = 0xffffff9c;
          this[0x6c] = (QNP1000TPanelHandlerPrivate)0x0;
        }
      }
      else {
        iVar6 = *(int *)(this + 0x74);
        uVar7 = *(int *)(this + 0x78) << 3;
        if (*(uint *)(iVar6 + 8) <= uVar7) {
          (*(code *)PTR_msg_index_0054bc50)();
          iVar6 = *(int *)(this + 0x74);
          uVar7 = 0;
        }
        uVar2 = *(ushort *)(pQVar12 + -2);
        puVar4 = (uint *)(uVar7 + *(int *)(iVar6 + 4));
        *puVar4 = (uint)*(ushort *)(pQVar12 + -4);
        puVar4[1] = (uint)uVar2;
        iVar8 = *(int *)(this + 0x80);
        uVar7 = iVar8 + 1;
        *(uint *)(this + 0x80) = uVar7;
        if (uVar7 < 5) {
          uVar7 = *(int *)(this + 0x78) << 3;
          if (*(uint *)(iVar6 + 8) <= uVar7) {
            (*(code *)PTR_msg_index_0054bc50)();
            iVar6 = *(int *)(this + 0x74);
            uVar7 = 0;
          }
          piVar5 = (int *)(uVar7 + *(int *)(iVar6 + 4));
          *(int *)(local_30 + 4) = *(int *)(local_30 + 4) + piVar5[1];
          uVar9 = *(int *)(this + 0x78) + 1;
          iVar6 = *(int *)(this + 0x74);
          uVar7 = *(uint *)(this + 0x7c);
          *(int *)(this + 100) = *(int *)(this + 100) + *piVar5;
          *(uint *)(this + 0x78) = uVar9;
        }
        else {
          iVar11 = *(int *)(this + 0x74);
          uVar9 = iVar8 + 2;
          uVar7 = *(uint *)(iVar11 + 8) >> 3;
          if (uVar9 < uVar7) {
            piVar14[1] = 0;
            *piVar14 = 0;
            uVar10 = *(int *)(this + 0x78) << 3;
            iVar13 = *(int *)(this + 0x68);
            iVar8 = *(int *)(this + 100);
            uVar7 = uVar9;
            if (*(uint *)(iVar6 + 8) <= uVar10) goto LAB_0021e218;
          }
          else {
            piVar14[1] = 0;
            *piVar14 = 0;
            uVar10 = *(int *)(this + 0x78) << 3;
            iVar13 = *(int *)(this + 0x68);
            iVar8 = *(int *)(this + 100);
            if (*(uint *)(iVar6 + 8) <= uVar10) {
LAB_0021e218:
              (*(code *)PTR_msg_index_0054bc50)();
              iVar11 = *(int *)(this + 0x74);
              uVar10 = 0;
              iVar6 = iVar11;
            }
          }
          piVar5 = (int *)(uVar10 + *(int *)(iVar6 + 4));
          iVar8 = iVar8 + *piVar5;
          iVar13 = iVar13 + piVar5[1];
          if (*(uint *)(iVar11 + 8) >> 3 <= *(uint *)(this + 0x80)) {
            uVar9 = *(int *)(this + 0x7c) << 3;
            if (*(uint *)(iVar11 + 8) <= uVar9) {
              (*(code *)PTR_msg_index_0054bc50)();
              iVar6 = *(int *)(this + 0x74);
              uVar9 = 0;
            }
            piVar5 = (int *)(uVar9 + *(int *)(iVar6 + 4));
            iVar13 = iVar13 - piVar5[1];
            iVar8 = iVar8 - *piVar5;
          }
          iVar6 = uVar7 - 1;
          if (iVar6 == 0) {
            (*(code *)PTR_warningDivByZero_0054a510)();
          }
          puVar3 = PTR_transform_0054d5a8;
          if (iVar6 == 0) {
            trap(0x1c00);
          }
          *piVar14 = iVar8 / iVar6;
          if (iVar6 == 0) {
            trap(0x1c00);
          }
          piVar14[1] = iVar13 / iVar6;
          (*(code *)puVar3)(&local_38,this,piVar14);
          QVar1 = this[0x6c];
          *piVar14 = local_38;
          piVar14[1] = local_34;
          if (QVar1 == (QNP1000TPanelHandlerPrivate)0x0) {
            *(int *)(this + 0x5c) = local_38;
            *(int *)(this + 0x60) = local_34;
          }
          iVar6 = (*piVar14 - *(int *)(this + 0x5c)) * (*piVar14 - *(int *)(this + 0x5c)) +
                  (piVar14[1] - *(int *)(local_2c + 4)) * (piVar14[1] - *(int *)(local_2c + 4));
          if (iVar6 < 10000) {
            if (QVar1 == (QNP1000TPanelHandlerPrivate)0x0) {
              (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar14,1);
              iVar6 = piVar14[1];
              *(int *)(this + 0x5c) = *piVar14;
              *(int *)(this + 0x60) = iVar6;
              this[0x6c] = (QNP1000TPanelHandlerPrivate)0x1;
LAB_0021e00c:
              iVar6 = *(int *)(this + 0x74);
              uVar9 = *(int *)(this + 0x78) + 1;
              *(uint *)(this + 0x78) = uVar9;
              if (*(uint *)(this + 0x80) < *(uint *)(iVar6 + 8) >> 3) {
LAB_0021e2cc:
                uVar7 = *(uint *)(this + 0x7c);
                *(int *)(this + 0x68) = iVar13;
                *(int *)(this + 100) = iVar8;
                goto LAB_0021e138;
              }
            }
            else {
              if ((iVar6 < 5) && (*(int *)(this + 0x84) < 3)) {
                *(int *)(this + 0x84) = *(int *)(this + 0x84) + 1;
                goto LAB_0021e00c;
              }
              (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar14,1);
              iVar11 = *piVar14;
              iVar6 = *(int *)(this + 0x74);
              uVar9 = *(int *)(this + 0x78) + 1;
              *(int *)(this + 0x60) = piVar14[1];
              *(int *)(this + 0x5c) = iVar11;
              *(undefined4 *)(this + 0x84) = 0;
              *(uint *)(this + 0x78) = uVar9;
              if (*(uint *)(this + 0x80) < *(uint *)(iVar6 + 8) >> 3) goto LAB_0021e2cc;
            }
            *(int *)(this + 0x68) = iVar13;
            uVar7 = *(int *)(this + 0x7c) + 1;
            *(uint *)(this + 0x7c) = uVar7;
            *(int *)(this + 100) = iVar8;
          }
          else {
            uVar9 = *(uint *)(this + 0x78);
            iVar6 = *(int *)(this + 0x74);
            uVar7 = *(uint *)(this + 0x7c);
            *(int *)(this + 0x80) = *(int *)(this + 0x80) + -1;
          }
        }
LAB_0021e138:
        if (*(uint *)(iVar6 + 8) >> 3 <= uVar9) {
          *(undefined4 *)(this + 0x78) = 0;
        }
        if (uVar7 < *(uint *)(iVar6 + 8) >> 3) {
          iVar6 = *(int *)(this + 0x88);
        }
        else {
          iVar6 = *(int *)(this + 0x88);
          *(undefined4 *)(this + 0x7c) = 0;
        }
      }
      iVar15 = iVar15 + 10;
      pQVar12 = pQVar12 + 10;
      iVar8 = iVar6 - iVar15;
    } while (9 < iVar6 - iVar15);
LAB_0021e080:
    if (0 < iVar8) {
      pQVar12 = this + iVar15 + 0x8c;
      iVar6 = 0;
      do {
        iVar15 = iVar6 + 1;
        this[iVar6 + 0x8c] = *pQVar12;
        pQVar12 = pQVar12 + 1;
        iVar6 = iVar15;
      } while (iVar15 != iVar8);
    }
    *(int *)(this + 0x88) = iVar8;
  }
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::initMetaObject @ 0021ec6c ==== */

/* QNP1000TPanelHandlerPrivate::initMetaObject() */

void QNP1000TPanelHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00549dc4 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054a03c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2440), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2db0,puVar1 + 0x2440);
  }
                    /* WARNING: Could not recover jumptable at 0x0021ecf8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00550e2c)();
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate @ 0021f55c ==== */

/* QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate
          (QNP1000TPanelHandlerPrivate *this,undefined4 param_2,undefined4 param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_0054de00 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 100) = 0;
  *(undefined4 *)(this + 0x68) = 0;
  (*(code *)puVar1)(this + 0x70,0x28);
  puVar1 = PTR_operator__0054cdd4;
  *(undefined **)(this + 0x70) = PTR_vtable_0054dd78 + 8;
  *(undefined4 *)(this + 0x78) = 0;
  *(undefined4 *)(this + 0x7c) = 0;
  *(undefined4 *)(this + 0x80) = 0;
  *(undefined4 *)(this + 0x84) = 0;
  (*(code *)puVar1)(param_3,param_3);
  iVar3 = (*(code *)PTR_open_0054ad24)(PTR_UINT_005486a0 + 0x2f40,0x80);
  puVar2 = PTR___errno_location_0054f30c;
  puVar1 = PTR_operator_new_00549ef4;
  *(int *)(this + 0x58) = iVar3;
  if (iVar3 < 0) {
    puVar5 = (undefined4 *)(*(code *)puVar2)(0x30);
    uVar4 = (*(code *)PTR_strerror_0054fa88)(*puVar5);
                    /* WARNING: Could not recover jumptable at 0x0021f6dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x2f4c,uVar4);
    return;
  }
  uVar4 = (*(code *)puVar1)();
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar4,*(undefined4 *)(this + 0x58),0,this,0);
  (*(code *)PTR_connect_00550130)(uVar4,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x2f68);
  *(undefined4 *)(this + 0x88) = 0;
  this[0x6c] = (QNP1000TPanelHandlerPrivate)0x0;
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate @ 0021f6e4 ==== */

/* QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QNP1000TPanelHandlerPrivate::QNP1000TPanelHandlerPrivate
          (QNP1000TPanelHandlerPrivate *this,undefined4 param_2,undefined4 param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_0054de00 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 100) = 0;
  *(undefined4 *)(this + 0x68) = 0;
  (*(code *)puVar1)(this + 0x70,0x28);
  puVar1 = PTR_operator__0054cdd4;
  *(undefined **)(this + 0x70) = PTR_vtable_0054dd78 + 8;
  *(undefined4 *)(this + 0x78) = 0;
  *(undefined4 *)(this + 0x7c) = 0;
  *(undefined4 *)(this + 0x80) = 0;
  *(undefined4 *)(this + 0x84) = 0;
  (*(code *)puVar1)(param_3,param_3);
  iVar3 = (*(code *)PTR_open_0054ad24)(PTR_UINT_005486a0 + 0x2f40,0x80);
  puVar2 = PTR___errno_location_0054f30c;
  puVar1 = PTR_operator_new_00549ef4;
  *(int *)(this + 0x58) = iVar3;
  if (iVar3 < 0) {
    puVar5 = (undefined4 *)(*(code *)puVar2)(0x30);
    uVar4 = (*(code *)PTR_strerror_0054fa88)(*puVar5);
                    /* WARNING: Could not recover jumptable at 0x0021f864. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x2f4c,uVar4);
    return;
  }
  uVar4 = (*(code *)puVar1)();
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar4,*(undefined4 *)(this + 0x58),0,this,0);
  (*(code *)PTR_connect_00550130)(uVar4,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x2f68);
  *(undefined4 *)(this + 0x88) = 0;
  this[0x6c] = (QNP1000TPanelHandlerPrivate)0x0;
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate @ 002226dc ==== */

/* QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate() */

void __thiscall
QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate(QNP1000TPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054de00 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)(this + 0x70) = puVar2;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x00222794. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate @ 0022279c ==== */

/* QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate() */

void __thiscall
QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate(QNP1000TPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054de00 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar3 = PTR_vtable_00551528 + 8;
  *(undefined **)(this + 0x70) = puVar3;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar3;
  *(undefined **)this = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x0022283c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate @ 00222844 ==== */

/* QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate() */

void __thiscall
QNP1000TPanelHandlerPrivate::~QNP1000TPanelHandlerPrivate(QNP1000TPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054de00 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar3 = PTR_vtable_00551528 + 8;
  *(undefined **)(this + 0x70) = puVar3;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar3;
  *(undefined **)this = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x002228e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QNP1000TPanelHandlerPrivate::metaObject @ 00222aac ==== */

/* QNP1000TPanelHandlerPrivate::metaObject() const */

void QNP1000TPanelHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00550e2c)();
  return;
}

