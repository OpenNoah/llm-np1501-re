
/* ==== QCalibratedMouseHandler::className @ 000de570 ==== */

/* QCalibratedMouseHandler::className() const */

undefined * QCalibratedMouseHandler::className(void)

{
  return PTR_LAB_0054868c + 0x2440;
}


/* ==== QCalibratedMouseHandler::staticMetaObject @ 000deee8 ==== */

/* QCalibratedMouseHandler::staticMetaObject() */

int QCalibratedMouseHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  puVar2 = PTR_metaObj_00550984;
  if (*(int *)PTR_metaObj_00550984 == 0) {
    (*(code *)PTR_staticMetaObject_0054ac04)();
    uVar3 = (*(code *)PTR_new_metaobject_00551114)
                      (PTR_LAB_0054868c + 0x2440,PTR_LAB_0054868c + 0x2430,0,0,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar2 = uVar3;
    (*(code *)puVar1)(uVar3,0);
    return *(int *)puVar2;
  }
  return *(int *)PTR_metaObj_00550984;
}


/* ==== QCalibratedMouseHandler::tr @ 000eca9c ==== */

/* QCalibratedMouseHandler::tr(char const*, char const*) */

char * QCalibratedMouseHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_LAB_0054868c + 0x2440,param_2);
  return param_1;
}


/* ==== QCalibratedMouseHandler::tr @ 000ecaf8 ==== */

/* QCalibratedMouseHandler::tr(char const*) */

QCalibratedMouseHandler * __thiscall
QCalibratedMouseHandler::tr(QCalibratedMouseHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_LAB_0054868c + 0x2440,param_1,0);
  return this;
}


/* ==== QCalibratedMouseHandler::initMetaObject @ 000fdab4 ==== */

/* QCalibratedMouseHandler::initMetaObject() */

void QCalibratedMouseHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00550984 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054e01c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2430), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_LAB_0054868c + 0x2440,puVar1 + 0x2430);
  }
                    /* WARNING: Could not recover jumptable at 0x000fdb40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054940c)();
  return;
}


/* ==== QCalibratedMouseHandler::metaObject @ 001021bc ==== */

/* QCalibratedMouseHandler::metaObject() const */

void QCalibratedMouseHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054940c)();
  return;
}


/* ==== QCalibratedMouseHandler::~QCalibratedMouseHandler @ 001030d8 ==== */

/* QCalibratedMouseHandler::~QCalibratedMouseHandler() */

void __thiscall QCalibratedMouseHandler::~QCalibratedMouseHandler(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x00103148. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QCalibratedMouseHandler::~QCalibratedMouseHandler @ 00103150 ==== */

/* QCalibratedMouseHandler::~QCalibratedMouseHandler() */

void __thiscall QCalibratedMouseHandler::~QCalibratedMouseHandler(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x001031a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== limitToScreen @ 0021b880 ==== */

/* limitToScreen(QPoint&) */

void limitToScreen(QPoint *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)param_1;
  iVar3 = *(int *)PTR_qt_screen_0054fc1c;
  iVar1 = *(int *)(iVar3 + 0x430) + -1;
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  if (iVar2 < iVar1) {
    iVar1 = iVar2;
  }
  *(int *)param_1 = iVar1;
  iVar1 = *(int *)(param_1 + 4);
  iVar2 = *(int *)(iVar3 + 0x434) + -1;
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  if (iVar2 < iVar1) {
    iVar1 = iVar2;
  }
  *(int *)(param_1 + 4) = iVar1;
  return;
}


/* ==== QCalibratedMouseHandler::clearCalibration @ 0021b900 ==== */

/* QCalibratedMouseHandler::clearCalibration() */

void __thiscall QCalibratedMouseHandler::clearCalibration(QCalibratedMouseHandler *this)

{
  *(undefined4 *)(this + 0x3c) = 1;
  *(undefined4 *)(this + 0x24) = 1;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined4 *)(this + 0x2c) = 0;
  *(undefined4 *)(this + 0x30) = 0;
  *(undefined4 *)(this + 0x34) = 1;
  *(undefined4 *)(this + 0x38) = 0;
  return;
}


/* ==== QVrTPanelHandlerPrivate::readMouseData @ 0021b924 ==== */

/* QVrTPanelHandlerPrivate::readMouseData() */

void QVrTPanelHandlerPrivate::readMouseData(void)

{
  return;
}


/* ==== QTPanelHandlerPrivate::readMouseData @ 0021b92c ==== */

/* QTPanelHandlerPrivate::readMouseData() */

void QTPanelHandlerPrivate::readMouseData(void)

{
  return;
}


/* ==== QYopyTPanelHandlerPrivate::readMouseData @ 0021b934 ==== */

/* QYopyTPanelHandlerPrivate::readMouseData() */

void QYopyTPanelHandlerPrivate::readMouseData(void)

{
  return;
}


/* ==== QCustomTPanelHandlerPrivate::readMouseData @ 0021b93c ==== */

/* QCustomTPanelHandlerPrivate::readMouseData() */

void QCustomTPanelHandlerPrivate::readMouseData(void)

{
  return;
}


/* ==== QTSLibHandlerPrivate::openTs @ 0021b944 ==== */

/* QTSLibHandlerPrivate::openTs() */

void QTSLibHandlerPrivate::openTs(void)

{
  return;
}


/* ==== QTSLibHandlerPrivate::closeTs @ 0021b94c ==== */

/* QTSLibHandlerPrivate::closeTs() */

void __thiscall QTSLibHandlerPrivate::closeTs(QTSLibHandlerPrivate *this)

{
  int *piVar1;
  
  piVar1 = *(int **)(this + 0x5c);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))(piVar1);
  }
  *(undefined4 *)(this + 0x5c) = 0;
  *(uint *)(this + 0x58) = *(uint *)(this + 0x58) & 0xfffffffe;
  return;
}


/* ==== QTSLibHandlerPrivate::clearCalibration @ 0021b9ac ==== */

/* QTSLibHandlerPrivate::clearCalibration() */

void __thiscall QTSLibHandlerPrivate::clearCalibration(QTSLibHandlerPrivate *this)

{
  *(uint *)(this + 0x58) = *(uint *)(this + 0x58) | 1;
  return;
}


/* ==== QTSLibHandlerPrivate::readMouseData @ 0021b9c0 ==== */

/* QTSLibHandlerPrivate::readMouseData() */

void QTSLibHandlerPrivate::readMouseData(void)

{
  return;
}


/* ==== QTSLibHandlerPrivate::interpolateSample @ 0021b9c8 ==== */

/* QTSLibHandlerPrivate::interpolateSample() */

void QTSLibHandlerPrivate::interpolateSample(void)

{
  return;
}


/* ==== QTSLibHandlerPrivate::sortByX @ 0021b9d0 ==== */

/* QTSLibHandlerPrivate::sortByX(void const*, void const*) */

undefined4 QTSLibHandlerPrivate::sortByX(void *param_1,void *param_2)

{
  return 0;
}


/* ==== QTSLibHandlerPrivate::sortByY @ 0021b9d8 ==== */

/* QTSLibHandlerPrivate::sortByY(void const*, void const*) */

undefined4 QTSLibHandlerPrivate::sortByY(void *param_1,void *param_2)

{
  return 0;
}


/* ==== QAutoMouseHandler::className @ 0021b9e0 ==== */

/* QAutoMouseHandler::className() const */

undefined * QAutoMouseHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x2d6c;
}


/* ==== QVrTPanelHandlerPrivate::className @ 0021ba10 ==== */

/* QVrTPanelHandlerPrivate::className() const */

undefined * QVrTPanelHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2d98;
}


/* ==== QTPanelHandlerPrivate::className @ 0021ba40 ==== */

/* QTPanelHandlerPrivate::className() const */

undefined * QTPanelHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2dcc;
}


/* ==== QYopyTPanelHandlerPrivate::className @ 0021ba58 ==== */

/* QYopyTPanelHandlerPrivate::className() const */

undefined * QYopyTPanelHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2de4;
}


/* ==== QCustomTPanelHandlerPrivate::className @ 0021ba70 ==== */

/* QCustomTPanelHandlerPrivate::className() const */

undefined * QCustomTPanelHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2e00;
}


/* ==== QTSLibHandlerPrivate::className @ 0021baa0 ==== */

/* QTSLibHandlerPrivate::className() const */

undefined * QTSLibHandlerPrivate::className(void)

{
  return PTR_UINT_005486a0 + 0x2e34;
}


/* ==== QTSLibHandlerPrivate::staticMetaObject @ 0021bab8 ==== */

/* QTSLibHandlerPrivate::staticMetaObject() */

int QTSLibHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054bebc;
  if (*(int *)PTR_metaObj_0054bebc == 0) {
    (*(code *)PTR_staticMetaObject_0054940c)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20b8);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20bc);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2e34,puVar1 + 0x2440,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054bebc;
}


/* ==== QTPanelHandlerPrivate::staticMetaObject @ 0021bbf0 ==== */

/* QTPanelHandlerPrivate::staticMetaObject() */

int QTPanelHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054d4dc;
  if (*(int *)PTR_metaObj_0054d4dc == 0) {
    (*(code *)PTR_staticMetaObject_0054940c)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20d8);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20dc);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2dcc,puVar1 + 0x2440,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054d4dc;
}


/* ==== QVrTPanelHandlerPrivate::staticMetaObject @ 0021be60 ==== */

/* QVrTPanelHandlerPrivate::staticMetaObject() */

int QVrTPanelHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  puVar3 = PTR_metaObj_0054cc3c;
  if (*(int *)PTR_metaObj_0054cc3c == 0) {
    (*(code *)PTR_staticMetaObject_0054940c)();
    uVar9 = *(undefined4 *)(PTR_PTR_00548684 + 0x20f4);
    uVar10 = *(undefined4 *)(PTR_PTR_00548684 + 0x20ec);
    uVar5 = *(undefined4 *)(PTR_PTR_00548684 + 0x20f0);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20e8);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(2);
    puVar7 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(2);
    puVar1 = PTR_LAB_0054868c;
    *puVar6 = PTR_UINT_005486a0 + 0x2e5c;
    puVar6[1] = uVar5;
    puVar2 = PTR_UINT_005486a0;
    puVar6[2] = uVar9;
    *puVar7 = 0;
    puVar6[3] = puVar2 + 0x2e4c;
    puVar6[4] = uVar8;
    puVar4 = PTR_new_metaobject_00551114;
    puVar2 = PTR_UINT_005486a0;
    puVar6[5] = uVar10;
    puVar7[1] = 0;
    uVar5 = (*(code *)puVar4)(puVar2 + 0x2d98,puVar1 + 0x2440,puVar6,2,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar5;
    (*(code *)puVar1)(uVar5,puVar7);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054cc3c;
}


/* ==== QTSLibHandlerPrivate::tr @ 0021bfdc ==== */

/* QTSLibHandlerPrivate::tr(char const*, char const*) */

char * QTSLibHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2e34,param_2);
  return param_1;
}


/* ==== QTSLibHandlerPrivate::tr @ 0021c038 ==== */

/* QTSLibHandlerPrivate::tr(char const*) */

QTSLibHandlerPrivate * __thiscall QTSLibHandlerPrivate::tr(QTSLibHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2e34,param_1,0);
  return this;
}


/* ==== QCustomTPanelHandlerPrivate::tr @ 0021c14c ==== */

/* QCustomTPanelHandlerPrivate::tr(char const*, char const*) */

char * QCustomTPanelHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2e00,param_2);
  return param_1;
}


/* ==== QCustomTPanelHandlerPrivate::tr @ 0021c1a8 ==== */

/* QCustomTPanelHandlerPrivate::tr(char const*) */

QCustomTPanelHandlerPrivate * __thiscall
QCustomTPanelHandlerPrivate::tr(QCustomTPanelHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2e00,param_1,0);
  return this;
}


/* ==== QYopyTPanelHandlerPrivate::tr @ 0021c204 ==== */

/* QYopyTPanelHandlerPrivate::tr(char const*, char const*) */

char * QYopyTPanelHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2de4,param_2);
  return param_1;
}


/* ==== QYopyTPanelHandlerPrivate::tr @ 0021c260 ==== */

/* QYopyTPanelHandlerPrivate::tr(char const*) */

QYopyTPanelHandlerPrivate * __thiscall
QYopyTPanelHandlerPrivate::tr(QYopyTPanelHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2de4,param_1,0);
  return this;
}


/* ==== QTPanelHandlerPrivate::tr @ 0021c2bc ==== */

/* QTPanelHandlerPrivate::tr(char const*, char const*) */

char * QTPanelHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2dcc,param_2);
  return param_1;
}


/* ==== QTPanelHandlerPrivate::tr @ 0021c318 ==== */

/* QTPanelHandlerPrivate::tr(char const*) */

QTPanelHandlerPrivate * __thiscall
QTPanelHandlerPrivate::tr(QTPanelHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2dcc,param_1,0);
  return this;
}


/* ==== QVrTPanelHandlerPrivate::tr @ 0021c42c ==== */

/* QVrTPanelHandlerPrivate::tr(char const*, char const*) */

char * QVrTPanelHandlerPrivate::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d98,param_2);
  return param_1;
}


/* ==== QVrTPanelHandlerPrivate::tr @ 0021c488 ==== */

/* QVrTPanelHandlerPrivate::tr(char const*) */

QVrTPanelHandlerPrivate * __thiscall
QVrTPanelHandlerPrivate::tr(QVrTPanelHandlerPrivate *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d98,param_1,0);
  return this;
}


/* ==== QAutoMouseHandler::tr @ 0021c59c ==== */

/* QAutoMouseHandler::tr(char const*, char const*) */

char * QAutoMouseHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d6c,param_2);
  return param_1;
}


/* ==== QAutoMouseHandler::tr @ 0021c5f8 ==== */

/* QAutoMouseHandler::tr(char const*) */

QAutoMouseHandler * __thiscall QAutoMouseHandler::tr(QAutoMouseHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x2d6c,param_1,0);
  return this;
}


/* ==== QCustomTPanelHandlerPrivate::staticMetaObject @ 0021c78c ==== */

/* QCustomTPanelHandlerPrivate::staticMetaObject() */

int QCustomTPanelHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054f940;
  if (*(int *)PTR_metaObj_0054f940 == 0) {
    (*(code *)PTR_staticMetaObject_0054ac04)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20c8);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20cc);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2e00,puVar1 + 0x2430,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054f940;
}


/* ==== QYopyTPanelHandlerPrivate::staticMetaObject @ 0021c8c4 ==== */

/* QYopyTPanelHandlerPrivate::staticMetaObject() */

int QYopyTPanelHandlerPrivate::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_00550ab8;
  if (*(int *)PTR_metaObj_00550ab8 == 0) {
    (*(code *)PTR_staticMetaObject_0054ac04)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x20d0);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x20d4);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e4c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2de4,puVar1 + 0x2430,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00550ab8;
}


/* ==== QAutoMouseHandler::staticMetaObject @ 0021cb34 ==== */

/* QAutoMouseHandler::staticMetaObject() */

int QAutoMouseHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_00549640;
  if (*(int *)PTR_metaObj_00549640 == 0) {
    (*(code *)PTR_staticMetaObject_0054ac04)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x2100);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x2104);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x2e6c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x2d6c,puVar1 + 0x2430,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00549640;
}


/* ==== QCalibratedMouseHandler::setFilterSize @ 0021ce54 ==== */

/* QCalibratedMouseHandler::setFilterSize(int) */

void __thiscall QCalibratedMouseHandler::setFilterSize(QCalibratedMouseHandler *this,int param_1)

{
  (*(code *)PTR_resize_0054cec0)(this + 0x40,param_1 << 3);
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  return;
}


/* ==== QAutoMouseHandler::notify @ 0021cea0 ==== */

/* QAutoMouseHandler::notify(int) */

void __thiscall QAutoMouseHandler::notify(QAutoMouseHandler *this,int param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)PTR_operator_new_00549ef4)(0x30);
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar1,param_1,0,this,0);
  (*(code *)PTR_connect_00550130)(uVar1,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x2e80);
                    /* WARNING: Could not recover jumptable at 0x0021cf40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_append_0054d92c)(this + 0xa4,uVar1);
  return;
}


/* ==== QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate @ 0021d118 ==== */

/* QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate() */

void __thiscall
QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate(QCustomTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054e22c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x0021d188. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate @ 0021d190 ==== */

/* QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate() */

void __thiscall
QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate(QCustomTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054e22c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d1ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate @ 0021d1f4 ==== */

/* QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate() */

void __thiscall
QCustomTPanelHandlerPrivate::~QCustomTPanelHandlerPrivate(QCustomTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054e22c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d250. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate @ 0021d258 ==== */

/* QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate() */

void __thiscall
QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate(QYopyTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00550c1c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x0021d2c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate @ 0021d2d0 ==== */

/* QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate() */

void __thiscall
QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate(QYopyTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00550c1c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d32c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate @ 0021d334 ==== */

/* QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate() */

void __thiscall
QYopyTPanelHandlerPrivate::~QYopyTPanelHandlerPrivate(QYopyTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00550c1c + 8;
  if (-1 < *(int *)(this + 0x24)) {
    (*(code *)puVar1)(*(int *)(this + 0x24));
  }
                    /* WARNING: Could not recover jumptable at 0x0021d390. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate @ 0021d5dc ==== */

/* QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate(QCustomTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  *(undefined **)this = PTR_vtable_0054e22c + 8;
  return;
}


/* ==== QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate @ 0021d630 ==== */

/* QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QCustomTPanelHandlerPrivate::QCustomTPanelHandlerPrivate(QCustomTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  *(undefined **)this = PTR_vtable_0054e22c + 8;
  return;
}


/* ==== QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate @ 0021d684 ==== */

/* QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate(QYopyTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  *(undefined **)this = PTR_vtable_00550c1c + 8;
  return;
}


/* ==== QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate @ 0021d6d8 ==== */

/* QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QYopyTPanelHandlerPrivate::QYopyTPanelHandlerPrivate(QYopyTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  *(undefined **)this = PTR_vtable_00550c1c + 8;
  return;
}


/* ==== QCalibratedMouseHandler::getCalibration @ 0021d72c ==== */

/* QCalibratedMouseHandler::getCalibration(QWSPointerCalibrationData*) */

void __thiscall
QCalibratedMouseHandler::getCalibration
          (QCalibratedMouseHandler *this,QWSPointerCalibrationData *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar1 = *(int *)(this + 0x3c);
  iVar2 = *(int *)(this + 0x24);
  iVar3 = *(int *)(this + 0x34);
  iVar4 = *(int *)(this + 0x38);
  uVar5 = *(undefined4 *)(param_1 + 0x50);
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  iVar6 = (iVar1 * *(int *)(param_1 + 0x28) - *(int *)(this + 0x2c)) / iVar2;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  *(int *)(param_1 + 0x10) =
       iVar6 - (iVar1 * (*(int *)(param_1 + 0x28) - *(int *)(param_1 + 0x38))) / iVar2;
  iVar2 = (iVar1 * *(int *)(param_1 + 0x2c) - iVar4) / iVar3;
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  *(int *)param_1 = iVar6;
  *(int *)(param_1 + 0x14) =
       iVar2 - (iVar1 * (*(int *)(param_1 + 0x2c) - *(int *)(param_1 + 0x3c))) / iVar3;
  *(int *)(param_1 + 4) = iVar2;
  *(undefined4 *)(this + 0x54) = *(undefined4 *)(param_1 + 0x54);
  *(undefined4 *)(this + 0x50) = uVar5;
  return;
}


/* ==== QCalibratedMouseHandler::transform @ 0021dc7c ==== */

/* QCalibratedMouseHandler::transform(QPoint const&) */

QPoint * QCalibratedMouseHandler::transform(QPoint *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int in_a1;
  int *in_a2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = PTR_qDebug_00548b00;
  iVar4 = *in_a2;
  iVar3 = in_a2[1];
  iVar5 = *(int *)(in_a1 + 0x3c);
  iVar6 = *(int *)(in_a1 + 0x54);
  puVar2 = PTR_UINT_005486a0 + 0x2ec8;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  *(int *)param_1 =
       (iVar3 * *(int *)(in_a1 + 0x28) + iVar4 * *(int *)(in_a1 + 0x24) + *(int *)(in_a1 + 0x2c)) /
       iVar5 - *(int *)(in_a1 + 0x50);
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  *(int *)(param_1 + 4) =
       (iVar3 * *(int *)(in_a1 + 0x34) + iVar4 * *(int *)(in_a1 + 0x30) + *(int *)(in_a1 + 0x38)) /
       iVar5 - iVar6;
  (*(code *)puVar1)(puVar2);
  return param_1;
}


/* ==== QCalibratedMouseHandler::sendFiltered @ 0021e34c ==== */

/* QCalibratedMouseHandler::sendFiltered(QPoint const&, int) */

undefined4 __thiscall
QCalibratedMouseHandler::sendFiltered(QCalibratedMouseHandler *this,QPoint *param_1,int param_2)

{
  bool bVar1;
  undefined *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  uint uVar13;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  if (param_2 == 0) {
    if (*(uint *)(*(int *)(this + 0x44) + 8) >> 3 <= *(uint *)(this + 0x4c)) {
      (*(code *)PTR_mouseChanged_0054a3b0)(this,*(undefined4 *)(PTR_PTR_00548684 + 0x2108));
    }
    uVar8 = 1;
    *(undefined4 *)(this + 0x4c) = 0;
    *(undefined4 *)(this + 0x48) = 0;
  }
  else {
    iVar9 = *(int *)(this + 0x44);
    uVar7 = *(int *)(this + 0x48) << 3;
    if (*(uint *)(iVar9 + 8) <= uVar7) {
      (*(code *)PTR_msg_index_0054bc50)();
      iVar9 = *(int *)(this + 0x44);
      uVar7 = 0;
    }
    uVar8 = *(undefined4 *)param_1;
    puVar3 = (undefined4 *)(*(int *)(iVar9 + 4) + uVar7);
    puVar3[1] = *(undefined4 *)(param_1 + 4);
    *puVar3 = uVar8;
    iVar5 = *(int *)(this + 0x4c);
    iVar10 = *(int *)(this + 0x44);
    *(uint *)(this + 0x4c) = iVar5 + 1U;
    uVar7 = *(uint *)(iVar10 + 8) >> 3;
    uVar8 = 0;
    if (uVar7 <= iVar5 + 1U) {
      uVar13 = 0;
      if (uVar7 != 0) {
        piVar12 = *(int **)(PTR_PTR_00548684 + 0x2108);
        uVar11 = 0;
        iVar5 = 0;
        uVar7 = 0;
        do {
          uVar6 = uVar7;
          if (*(uint *)(iVar9 + 8) <= uVar7) {
            (*(code *)PTR_msg_index_0054bc50)(uVar7);
            iVar9 = *(int *)(this + 0x44);
            uVar6 = 0;
          }
          piVar4 = (int *)(uVar6 + *(int *)(iVar9 + 4));
          local_3c = piVar12[1] - piVar4[1];
          local_40 = *piVar12 - *piVar4;
          iVar9 = (*(code *)PTR_manhattanLength_0054bc24)(&local_40);
          uVar7 = uVar7 + 8;
          if (iVar5 < iVar9) {
            iVar5 = iVar9;
            uVar13 = uVar11;
          }
          iVar9 = *(int *)(this + 0x44);
          uVar11 = uVar11 + 1;
          iVar10 = iVar9;
        } while (uVar11 < *(uint *)(iVar9 + 8) >> 3);
      }
      local_38 = 0;
      local_34 = 0;
      uVar7 = 0;
      if (*(uint *)(iVar10 + 8) >> 3 != 0) {
        bVar1 = true;
        uVar11 = 0;
        do {
          if (uVar11 != uVar13) {
            if (bVar1) {
              iVar9 = *(int *)(this + 0x44);
              if (uVar7 < *(uint *)(iVar9 + 8)) {
                uVar6 = uVar7;
              }
              else {
                (*(code *)PTR_msg_index_0054bc50)(uVar7);
                iVar9 = *(int *)(this + 0x44);
                uVar6 = 0;
                iVar10 = iVar9;
              }
              bVar1 = false;
              piVar12 = (int *)(*(int *)(iVar9 + 4) + uVar6);
              local_34 = piVar12[1];
              local_38 = *piVar12;
            }
            else {
              iVar9 = *(int *)(this + 0x44);
              if (uVar7 < *(uint *)(iVar9 + 8)) {
                uVar6 = uVar7;
              }
              else {
                (*(code *)PTR_msg_index_0054bc50)(uVar7);
                iVar9 = *(int *)(this + 0x44);
                uVar6 = 0;
                iVar10 = iVar9;
              }
              piVar12 = (int *)(uVar6 + *(int *)(iVar9 + 4));
              local_38 = local_38 + *piVar12;
              local_34 = local_34 + piVar12[1];
            }
          }
          uVar11 = uVar11 + 1;
          uVar7 = uVar7 + 8;
        } while (uVar11 < *(uint *)(iVar10 + 8) >> 3);
      }
      iVar9 = (*(uint *)(iVar10 + 8) >> 3) - 1;
      if (iVar9 == 0) {
        (*(code *)PTR_warningDivByZero_0054a510)();
      }
      local_38 = local_38 / iVar9;
      if (iVar9 == 0) {
        trap(0x1c00);
      }
      local_34 = local_34 / iVar9;
      if (iVar9 == 0) {
        trap(0x1c00);
      }
      (*(code *)PTR_transform_0054d5a8)(&local_30,this,&local_38);
      puVar2 = PTR_mouseChanged_0054a3b0;
      piVar12 = *(int **)(PTR_PTR_00548684 + 0x2108);
      local_38 = local_30;
      local_34 = local_2c;
      if (((local_30 == *piVar12) && (local_2c == piVar12[1])) &&
         (iVar10 = *(int *)(this + 0x44), *(uint *)(this + 0x4c) != *(uint *)(iVar10 + 8) >> 3)) {
        uVar8 = 0;
      }
      else {
        *piVar12 = local_30;
        piVar12[1] = local_2c;
        (*(code *)puVar2)(this,piVar12,param_2);
        iVar10 = *(int *)(this + 0x44);
        uVar8 = 1;
      }
    }
    iVar9 = *(int *)(this + 0x48);
    *(uint *)(this + 0x48) = iVar9 + 1U;
    if (*(uint *)(iVar10 + 8) >> 3 <= iVar9 + 1U) {
      *(undefined4 *)(this + 0x48) = 0;
    }
  }
  return uVar8;
}


/* ==== QVrTPanelHandlerPrivate::sendRelease @ 0021e7b4 ==== */

/* QVrTPanelHandlerPrivate::sendRelease() */

void __thiscall QVrTPanelHandlerPrivate::sendRelease(QVrTPanelHandlerPrivate *this)

{
                    /* WARNING: Could not recover jumptable at 0x0021e7cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_sendFiltered_0054ab9c)(this,*(undefined4 *)(PTR_PTR_00548684 + 0x2108),0);
  return;
}


/* ==== QAutoMouseHandler::closeDevices @ 0021e9a4 ==== */

/* QAutoMouseHandler::closeDevices() */

void __thiscall QAutoMouseHandler::closeDevices(QAutoMouseHandler *this)

{
  int iVar1;
  int iVar2;
  int iVar3;
  QAutoMouseHandler *pQVar4;
  int iVar5;
  
  if (0 < *(int *)(this + 0xc4)) {
    iVar5 = 0;
    iVar2 = -1;
    pQVar4 = this;
    do {
      iVar1 = *(int *)(pQVar4 + 0x24);
      iVar5 = iVar5 + 1;
      iVar3 = *(int *)(iVar1 + 4);
      if (iVar2 != iVar3) {
        (*(code *)PTR_close_00550684)(iVar3);
        iVar1 = *(int *)(pQVar4 + 0x24);
      }
      (*(code *)PTR_operator_delete_0054f0c8)(iVar1);
      pQVar4 = pQVar4 + 4;
      iVar2 = iVar3;
    } while (iVar5 < *(int *)(this + 0xc4));
  }
                    /* WARNING: Could not recover jumptable at 0x0021ea54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_clear_00549828)(this + 0xa4);
  return;
}


/* ==== QCustomTPanelHandlerPrivate::initMetaObject @ 0021ea5c ==== */

/* QCustomTPanelHandlerPrivate::initMetaObject() */

void QCustomTPanelHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054f940 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054e01c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2430), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2e00,puVar1 + 0x2430);
  }
                    /* WARNING: Could not recover jumptable at 0x0021eae8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054a61c)();
  return;
}


/* ==== QYopyTPanelHandlerPrivate::initMetaObject @ 0021eb0c ==== */

/* QYopyTPanelHandlerPrivate::initMetaObject() */

void QYopyTPanelHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00550ab8 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054e01c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2430), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2de4,puVar1 + 0x2430);
  }
                    /* WARNING: Could not recover jumptable at 0x0021eb98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054977c)();
  return;
}


/* ==== QTPanelHandlerPrivate::initMetaObject @ 0021ebbc ==== */

/* QTPanelHandlerPrivate::initMetaObject() */

void QTPanelHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054d4dc != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054a03c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2440), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2dcc,puVar1 + 0x2440);
  }
                    /* WARNING: Could not recover jumptable at 0x0021ec48. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00549450)();
  return;
}


/* ==== QVrTPanelHandlerPrivate::initMetaObject @ 0021ed1c ==== */

/* QVrTPanelHandlerPrivate::initMetaObject() */

void QVrTPanelHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054cc3c != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054a03c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2440), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2d98,puVar1 + 0x2440);
  }
                    /* WARNING: Could not recover jumptable at 0x0021eda8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054eaf4)();
  return;
}


/* ==== QAutoMouseHandler::initMetaObject @ 0021ee7c ==== */

/* QAutoMouseHandler::initMetaObject() */

void QAutoMouseHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00549640 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054e01c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2430), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2d6c,puVar1 + 0x2430);
  }
                    /* WARNING: Could not recover jumptable at 0x0021ef08. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054e480)();
  return;
}


/* ==== QTSLibHandlerPrivate::initMetaObject @ 0021ef2c ==== */

/* QTSLibHandlerPrivate::initMetaObject() */

void QTSLibHandlerPrivate::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054bebc != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054a03c)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x2440), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x2e34,puVar1 + 0x2440);
  }
                    /* WARNING: Could not recover jumptable at 0x0021efb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054c808)();
  return;
}


/* ==== QCalibratedMouseHandler::readCalibration @ 0021efdc ==== */

/* QCalibratedMouseHandler::readCalibration() */

void __thiscall QCalibratedMouseHandler::readCalibration(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 auStack_7c [48];
  undefined1 auStack_4c [52];
  
  (*(code *)PTR_QString_0054a6ec)(&local_88,PTR_UINT_005486a0 + 0x2ef4);
  (*(code *)PTR_QFile_0054a480)(auStack_7c,&local_88);
  iVar3 = (*(code *)PTR_open_0054e838)(auStack_7c,1);
  if (iVar3 == 0) {
    uVar4 = (*(code *)PTR_latin1_0054f874)(&local_88,auStack_7c);
    (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x2f20,uVar4);
  }
  else {
    (*(code *)PTR_QTextStream_0054cbac)(auStack_4c);
    local_84 = 0;
    local_80 = 0;
    uVar4 = (*(code *)PTR_operator>>_005497dc)(auStack_4c,this + 0x24);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x28);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x2c);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x30);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x34);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x38);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,this + 0x3c);
    uVar4 = (*(code *)PTR_operator>>_005497dc)(uVar4,&local_84);
    (*(code *)PTR_operator>>_005497dc)(uVar4,&local_80);
    *(undefined4 *)(this + 0x54) = local_80;
    puVar1 = PTR__QTextStream_005494ac;
    *(undefined4 *)(this + 0x50) = local_84;
    (*(code *)puVar1)(auStack_4c);
  }
  (*(code *)PTR__QFile_00551a2c)(auStack_7c);
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  iVar3 = *local_88;
  *local_88 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (local_88 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(local_88);
  }
  return;
}


/* ==== QCalibratedMouseHandler::QCalibratedMouseHandler @ 0021f224 ==== */

/* QCalibratedMouseHandler::QCalibratedMouseHandler() */

void __thiscall QCalibratedMouseHandler::QCalibratedMouseHandler(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  (*(code *)puVar1)(this + 0x40,0x28);
  puVar1 = PTR_clearCalibration_00551a8c;
  *(undefined **)(this + 0x40) = PTR_vtable_0054dd78 + 8;
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x54) = 0;
  (*(code *)puVar1)(this);
                    /* WARNING: Could not recover jumptable at 0x0021f2b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_readCalibration_0054eac4)(this);
  return;
}


/* ==== QCalibratedMouseHandler::QCalibratedMouseHandler @ 0021f2b8 ==== */

/* QCalibratedMouseHandler::QCalibratedMouseHandler() */

void __thiscall QCalibratedMouseHandler::QCalibratedMouseHandler(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  (*(code *)puVar1)(this + 0x40,0x28);
  puVar1 = PTR_clearCalibration_00551a8c;
  *(undefined **)(this + 0x40) = PTR_vtable_0054dd78 + 8;
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x54) = 0;
  (*(code *)puVar1)(this);
                    /* WARNING: Could not recover jumptable at 0x0021f344. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_readCalibration_0054eac4)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::QTSLibHandlerPrivate @ 0021f34c ==== */

/* QTSLibHandlerPrivate::QTSLibHandlerPrivate() */

void __thiscall QTSLibHandlerPrivate::QTSLibHandlerPrivate(QTSLibHandlerPrivate *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_vtable_0054ee10;
  *(uint *)(this + 0x58) = *(uint *)(this + 0x58) & 0xfffffffe;
  *(undefined **)this = puVar1 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
                    /* WARNING: Could not recover jumptable at 0x0021f3ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_openTs_0054e350)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::QTSLibHandlerPrivate @ 0021f3b4 ==== */

/* QTSLibHandlerPrivate::QTSLibHandlerPrivate() */

void __thiscall QTSLibHandlerPrivate::QTSLibHandlerPrivate(QTSLibHandlerPrivate *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_vtable_0054ee10;
  *(uint *)(this + 0x58) = *(uint *)(this + 0x58) & 0xfffffffe;
  *(undefined **)this = puVar1 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
                    /* WARNING: Could not recover jumptable at 0x0021f414. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_openTs_0054e350)(this);
  return;
}


/* ==== QTPanelHandlerPrivate::QTPanelHandlerPrivate @ 0021f41c ==== */

/* QTPanelHandlerPrivate::QTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QTPanelHandlerPrivate::QTPanelHandlerPrivate
          (QTPanelHandlerPrivate *this,undefined4 param_2,undefined4 param_3)

{
  undefined *puVar1;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_00550508 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 100) = 0;
  *(undefined4 *)(this + 0x68) = 0;
  (*(code *)puVar1)(this + 0x70,0x28);
  *(undefined4 *)(this + 0x84) = 0;
  puVar1 = PTR_vtable_0054dd78;
  *(undefined4 *)(this + 0x78) = 0;
  *(undefined **)(this + 0x70) = puVar1 + 8;
  *(undefined4 *)(this + 0x7c) = 0;
  *(undefined4 *)(this + 0x80) = 0;
                    /* WARNING: Could not recover jumptable at 0x0021f4b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator__0054cdd4)(param_3,param_3);
  return;
}


/* ==== QTPanelHandlerPrivate::QTPanelHandlerPrivate @ 0021f4bc ==== */

/* QTPanelHandlerPrivate::QTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall
QTPanelHandlerPrivate::QTPanelHandlerPrivate
          (QTPanelHandlerPrivate *this,undefined4 param_2,undefined4 param_3)

{
  undefined *puVar1;
  
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  puVar1 = PTR_QGArray_00550dfc;
  *(undefined **)this = PTR_vtable_00550508 + 8;
  *(undefined4 *)(this + 0x5c) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 100) = 0;
  *(undefined4 *)(this + 0x68) = 0;
  (*(code *)puVar1)(this + 0x70,0x28);
  *(undefined4 *)(this + 0x84) = 0;
  puVar1 = PTR_vtable_0054dd78;
  *(undefined4 *)(this + 0x78) = 0;
  *(undefined **)(this + 0x70) = puVar1 + 8;
  *(undefined4 *)(this + 0x7c) = 0;
  *(undefined4 *)(this + 0x80) = 0;
                    /* WARNING: Could not recover jumptable at 0x0021f554. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator__0054cdd4)(param_3,param_3);
  return;
}


/* ==== QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate @ 0021f86c ==== */

/* QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate(QVrTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  *(undefined **)this = PTR_vtable_00548e40 + 8;
  return;
}


/* ==== QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate @ 0021f8c0 ==== */

/* QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate(MouseProtocol, QString) */

void __thiscall QVrTPanelHandlerPrivate::QVrTPanelHandlerPrivate(QVrTPanelHandlerPrivate *this)

{
  (*(code *)PTR_QCalibratedMouseHandler_0054f620)();
  *(undefined **)this = PTR_vtable_00548e40 + 8;
  return;
}


/* ==== QCalibratedMouseHandler::writeCalibration @ 0021f914 ==== */

/* QCalibratedMouseHandler::writeCalibration() */

void __thiscall QCalibratedMouseHandler::writeCalibration(QCalibratedMouseHandler *this)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *local_80;
  undefined1 auStack_7c [48];
  undefined1 auStack_4c [52];
  
  (*(code *)PTR_QString_0054a6ec)(&local_80,PTR_UINT_005486a0 + 0x2ef4);
  (*(code *)PTR_QFile_0054a480)(auStack_7c,&local_80);
  iVar2 = (*(code *)PTR_open_0054e838)(auStack_7c,2);
  if (iVar2 == 0) {
    uVar3 = (*(code *)PTR_latin1_0054f874)(&local_80,auStack_7c);
    (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x2f9c,uVar3);
  }
  else {
    (*(code *)PTR_QTextStream_0054cbac)(auStack_4c);
    puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(auStack_4c,*(undefined4 *)(this + 0x24));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x28));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x2c));
    (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(auStack_4c,*(undefined4 *)(this + 0x30));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x34));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x38));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x3c));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x50));
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    (*(code *)PTR_operator<<_00548ba0)(uVar3,*(undefined4 *)(this + 0x54));
    (*(code *)PTR_qDebug_00548b00)
              (PTR_UINT_005486a0 + 0x2f7c,*(undefined4 *)(this + 0x50),*(undefined4 *)(this + 0x54))
    ;
    (*(code *)PTR__QTextStream_005494ac)(auStack_4c);
  }
  (*(code *)PTR__QFile_00551a2c)(auStack_7c);
  iVar2 = *local_80;
  *local_80 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_80 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return;
}


/* ==== QCalibratedMouseHandler::calibrate @ 0021fc34 ==== */

/* QCalibratedMouseHandler::calibrate(QWSPointerCalibrationData*) */

void __thiscall
QCalibratedMouseHandler::calibrate(QCalibratedMouseHandler *this,QWSPointerCalibrationData *param_1)

{
  undefined *UNRECOVERED_JUMPTABLE;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  UNRECOVERED_JUMPTABLE = PTR_writeCalibration_0054ef10;
  iVar3 = *(int *)(param_1 + 0x28);
  iVar5 = *(int *)param_1;
  iVar1 = iVar5 - *(int *)(param_1 + 0x10);
  iVar7 = ((iVar3 - *(int *)(param_1 + 0x38)) * 0x10000) / iVar1;
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  iVar4 = *(int *)(param_1 + 0x2c);
  iVar1 = *(int *)(param_1 + 0x3c);
  iVar6 = *(int *)(param_1 + 4);
  iVar2 = iVar6 - *(int *)(param_1 + 0x14);
  *(undefined4 *)(this + 0x3c) = 0x10000;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined4 *)(this + 0x30) = 0;
  *(int *)(this + 0x24) = iVar7;
  iVar1 = ((iVar4 - iVar1) * 0x10000) / iVar2;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  *(int *)(this + 0x34) = iVar1;
  *(int *)(this + 0x2c) = iVar3 * 0x10000 - iVar5 * iVar7;
                    /* WARNING: Could not recover jumptable at 0x0021fce0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  *(int *)(this + 0x38) = iVar4 * 0x10000 - iVar6 * iVar1;
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


/* ==== QTSLibHandlerPrivate::calibrate @ 0021fce8 ==== */

/* QTSLibHandlerPrivate::calibrate(QWSPointerCalibrationData*) */

void __thiscall
QTSLibHandlerPrivate::calibrate(QTSLibHandlerPrivate *this,QWSPointerCalibrationData *param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *local_98;
  undefined1 auStack_94 [48];
  undefined1 auStack_64 [52];
  int local_30;
  
  local_30 = *(int *)(param_1 + 4);
  iVar6 = *(int *)(param_1 + 0x38);
  iVar9 = *(int *)param_1;
  iVar7 = *(int *)(param_1 + 0x14);
  iVar5 = *(int *)(param_1 + 0x10);
  iVar10 = *(int *)(param_1 + 0x2c);
  iVar8 = *(int *)(param_1 + 0x28);
  iVar4 = *(int *)(param_1 + 0x3c);
  (*(code *)PTR_QString_0054a6ec)(&local_98,PTR_UINT_005486a0 + 0x2fbc);
  (*(code *)PTR_QFile_0054a480)(auStack_94,&local_98);
  iVar2 = (*(code *)PTR_open_0054e838)(auStack_94,2);
  puVar1 = PTR_s_________ddhhhhd_b________004efff8_8_00548690;
  iVar5 = iVar9 - iVar5;
  if (iVar2 == 0) {
    uVar3 = (*(code *)PTR_latin1_0054f874)(&local_98);
    (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x2f9c,uVar3);
  }
  else {
    iVar2 = ((iVar8 - iVar6) * 0x10000) / iVar5;
    if (iVar5 == 0) {
      trap(0x1c00);
    }
    iVar5 = ((iVar10 - iVar4) * 0x10000) / (local_30 - iVar7);
    if (local_30 - iVar7 == 0) {
      trap(0x1c00);
    }
    (*(code *)PTR_QTextStream_0054cbac)(auStack_64,auStack_94);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(auStack_64,iVar2);
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,0);
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,iVar8 * 0x10000 - iVar2 * iVar9);
    (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(auStack_64,0);
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,iVar5);
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    uVar3 = (*(code *)PTR_operator<<_00548ba0)(uVar3,iVar10 * 0x10000 - iVar5 * local_30);
    uVar3 = (*(code *)PTR_operator<<_0054b090)(uVar3,puVar1 + -0x54dc);
    (*(code *)PTR_operator<<_00548ba0)(uVar3,0x10000);
    (*(code *)PTR_flush_0054e328)(auStack_94);
    (*(code *)PTR_closeTs_00550b38)(this);
    (*(code *)PTR_openTs_0054e350)(this);
    (*(code *)PTR__QTextStream_005494ac)(auStack_64);
  }
  (*(code *)PTR__QFile_00551a2c)(auStack_94);
  iVar2 = *local_98;
  *local_98 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_98 == *(int **)PTR_shared_null_0054e894) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return;
}


/* ==== QAutoMouseHandler::~QAutoMouseHandler @ 00220078 ==== */

/* QAutoMouseHandler::~QAutoMouseHandler() */

void __thiscall QAutoMouseHandler::~QAutoMouseHandler(QAutoMouseHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_closeDevices_0054f098;
  *(undefined **)this = PTR_vtable_0054b268 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR_clear_00549828;
  *(undefined **)(this + 0xa4) = PTR_vtable_0054a568 + 8;
  (*(code *)puVar1)(this + 0xa4);
  (*(code *)PTR__QGList_0054f600)(this + 0xa4);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x00220118. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QAutoMouseHandler::~QAutoMouseHandler @ 00220120 ==== */

/* QAutoMouseHandler::~QAutoMouseHandler() */

void __thiscall QAutoMouseHandler::~QAutoMouseHandler(QAutoMouseHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_closeDevices_0054f098;
  *(undefined **)this = PTR_vtable_0054b268 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR_clear_00549828;
  *(undefined **)(this + 0xa4) = PTR_vtable_0054a568 + 8;
  (*(code *)puVar1)(this + 0xa4);
  (*(code *)PTR__QGList_0054f600)(this + 0xa4);
                    /* WARNING: Could not recover jumptable at 0x002201a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QAutoMouseHandler::~QAutoMouseHandler @ 002201b0 ==== */

/* QAutoMouseHandler::~QAutoMouseHandler() */

void __thiscall QAutoMouseHandler::~QAutoMouseHandler(QAutoMouseHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_closeDevices_0054f098;
  *(undefined **)this = PTR_vtable_0054b268 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR_clear_00549828;
  *(undefined **)(this + 0xa4) = PTR_vtable_0054a568 + 8;
  (*(code *)puVar1)(this + 0xa4);
  (*(code *)PTR__QGList_0054f600)(this + 0xa4);
                    /* WARNING: Could not recover jumptable at 0x00220238. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QAutoMouseHandler::openDevices @ 002210d8 ==== */

/* QAutoMouseHandler::openDevices() */

void __thiscall QAutoMouseHandler::openDevices(QAutoMouseHandler *this)

{
  undefined *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined2 local_a8;
  undefined1 local_a6;
  uint local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  uint auStack_94 [5];
  undefined4 local_80;
  undefined4 local_7c;
  uint local_78;
  undefined4 local_74;
  undefined1 local_70;
  undefined1 local_6b;
  undefined1 local_6a;
  int local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 *local_38;
  uint *local_34;
  uint *local_30;
  
  *(undefined4 *)(this + 0xc4) = 0;
  iVar2 = (*(code *)PTR_open_0054ad24)(PTR_UINT_005486a0 + 0x2fd8,0x82);
  if (iVar2 < 0) {
    local_38 = &local_b0;
  }
  else {
    iVar6 = *(int *)(this + 0xc4);
    puVar3 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x44);
    puVar3[1] = iVar2;
    puVar1 = PTR_tcflush_0054aa0c;
    *puVar3 = PTR_vtable_00549f5c + 8;
    puVar3[0xb] = 0;
    puVar3[0xc] = 0;
    puVar3[0xf] = 0;
    puVar3[0xe] = 0;
    puVar3[0xd] = 0;
    puVar3[10] = 0;
    (*(code *)puVar1)(iVar2,2);
    iVar4 = (*(code *)PTR_write_00550938)(puVar3[1],PTR_initseq_0055158c,6);
    if (iVar4 == 6) {
      (*(code *)PTR_usleep_00551c64)(10000);
      (*(code *)PTR_tcflush_0054aa0c)(puVar3[1],2);
      iVar4 = (*(code *)PTR_write_00550938)(puVar3[1],PTR_query_0054afd8,1);
      if (iVar4 == 1) {
        (*(code *)PTR_usleep_00551c64)(10000);
        iVar4 = (*(code *)PTR_read_00548bd0)(puVar3[1],auStack_94,0x14);
        if (iVar4 < 1) {
          puVar3[0xf] = 100;
        }
        else {
          puVar3[0xe] = 10;
          if (*(byte *)((int)auStack_94 + iVar4 + -1) - 3 < 2) {
            puVar3[0x10] = 4;
          }
          else {
            puVar3[0x10] = 3;
          }
        }
      }
      else {
        puVar3[0xf] = 100;
      }
    }
    else {
      puVar3[0xf] = 100;
    }
    puVar1 = PTR_notify_005505d4;
    local_38 = &local_b0;
    *(undefined4 **)(this + iVar6 * 4 + 0x24) = puVar3;
    *(int *)(this + 0xc4) = iVar6 + 1;
    (*(code *)puVar1)(this,iVar2);
  }
  local_a6 = PTR_UINT_005486a0[0x2fee];
  local_b0 = *(undefined4 *)(PTR_UINT_005486a0 + 0x2fe4);
  local_ac = *(undefined4 *)(PTR_UINT_005486a0 + 0x2fe8);
  local_a8 = *(undefined2 *)(PTR_UINT_005486a0 + 0x2fec);
  local_3c = *(undefined4 *)(PTR_UINT_005486a0 + 0x3188);
  local_44 = *(undefined4 *)(PTR_UINT_005486a0 + 0x3180);
  local_40 = *(undefined4 *)(PTR_UINT_005486a0 + 0x3184);
  local_48 = 0x30;
  local_34 = &local_a4;
  local_30 = auStack_94;
  do {
    local_a8 = CONCAT11((char)local_48,(undefined1)local_a8);
    iVar2 = (*(code *)PTR_open_0054ad24)(local_38,0x82);
    if (-1 < iVar2) {
      iVar4 = *(int *)(this + 0xc4);
      puVar3 = (undefined4 *)(*(code *)PTR_operator_new_00549ef4)(0x40);
      puVar1 = PTR_UINT_005486a0;
      puVar3[1] = iVar2;
      local_a4 = *(uint *)(puVar1 + 0x317c);
      puVar3[0xb] = 0;
      puVar3[0xc] = 0;
      puVar3[0xf] = 0;
      puVar3[0xe] = 0;
      puVar3[0xd] = 0;
      puVar3[10] = 0;
      *puVar3 = PTR_vtable_00550c78 + 8;
      local_a0 = local_44;
      local_9c = local_40;
      local_98 = local_3c;
      puVar7 = local_34;
      do {
        uVar5 = *puVar7;
        (*(code *)PTR_tcgetattr_00548bdc)(puVar3[1],&local_80);
        local_78 = uVar5 | 0xcc0;
        local_80 = 5;
        local_7c = 0;
        local_74 = 0;
        local_70 = 0;
        local_6a = 0;
        local_6b = 1;
        (*(code *)PTR_tcsetattr_0054f778)(puVar3[1],0x540e,&local_80);
        (*(code *)PTR_write_00550938)(puVar3[1],PTR_UINT_005486a0 + 0x2ef0,2);
        puVar7 = puVar7 + 1;
        (*(code *)PTR_usleep_00551c64)(10000);
        puVar1 = PTR_tcgetattr_00548bdc;
      } while (puVar7 != local_30);
      *puVar3 = PTR_vtable_0054b878 + 8;
      (*(code *)puVar1)(puVar3[1],&local_80);
      local_80 = 5;
      local_78 = 0xcf9;
      local_6b = 1;
      local_7c = 0;
      local_74 = 0;
      local_70 = 0;
      local_6a = 0;
      (*(code *)PTR_tcsetattr_0054f778)(puVar3[1],0x540e,&local_80);
      iVar6 = (*(code *)PTR_write_00550938)(puVar3[1],PTR_LAB_0054868c + 0x61c0,1);
      if (iVar6 == 1) {
        (*(code *)PTR_tcflush_0054aa0c)(puVar3[1],2);
      }
      else {
        puVar3[0xf] = 100;
      }
      puVar1 = PTR_operator_new_00549ef4;
      *(undefined4 **)(this + iVar4 * 4 + 0x24) = puVar3;
      *(int *)(this + 0xc4) = iVar4 + 1;
      puVar3 = (undefined4 *)(*(code *)puVar1)(0x44);
      puVar1 = PTR_UINT_005486a0;
      puVar3[1] = iVar2;
      local_a4 = *(uint *)(puVar1 + 0x317c);
      puVar3[0xb] = 0;
      puVar3[0xc] = 0;
      puVar3[0xf] = 0;
      puVar3[0xe] = 0;
      puVar3[0xd] = 0;
      puVar3[10] = 0;
      *puVar3 = PTR_vtable_00550c78 + 8;
      local_a0 = local_44;
      local_9c = local_40;
      local_98 = local_3c;
      puVar7 = local_34;
      do {
        uVar5 = *puVar7;
        (*(code *)PTR_tcgetattr_00548bdc)(puVar3[1],&local_80);
        local_78 = uVar5 | 0xcc0;
        local_80 = 5;
        local_7c = 0;
        local_74 = 0;
        local_70 = 0;
        local_6a = 0;
        local_6b = 1;
        (*(code *)PTR_tcsetattr_0054f778)(puVar3[1],0x540e,&local_80);
        (*(code *)PTR_write_00550938)(puVar3[1],PTR_UINT_005486a0 + 0x2ef0,2);
        puVar7 = puVar7 + 1;
        (*(code *)PTR_usleep_00551c64)(10000);
        puVar1 = PTR_tcgetattr_00548bdc;
      } while (puVar7 != local_30);
      *puVar3 = PTR_vtable_0054a7f4 + 8;
      puVar3[0x10] = 0;
      (*(code *)puVar1)(puVar3[1],&local_80);
      local_80 = 5;
      local_78 = 0xca9;
      local_6b = 1;
      local_7c = 0;
      local_74 = 0;
      local_70 = 0;
      local_6a = 0;
      (*(code *)PTR_tcsetattr_0054f778)(puVar3[1],0x540e,&local_80);
      iVar6 = (*(code *)PTR_write_00550938)(puVar3[1],PTR_LAB_0054868c + 0x61c0,1);
      if (iVar6 == 1) {
        (*(code *)PTR_tcflush_0054aa0c)(puVar3[1],2);
      }
      else {
        puVar3[0xf] = 100;
      }
      puVar1 = PTR_notify_005505d4;
      *(undefined4 **)(this + (iVar4 + 1) * 4 + 0x24) = puVar3;
      *(int *)(this + 0xc4) = iVar4 + 2;
      (*(code *)puVar1)(this,iVar2);
    }
    local_48 = local_48 + 1;
  } while (local_48 != 0x34);
  return;
}


/* ==== QAutoMouseHandler::readMouseData @ 00221740 ==== */

/* QAutoMouseHandler::readMouseData(int) */

void __thiscall QAutoMouseHandler::readMouseData(QAutoMouseHandler *this,int param_1)

{
  bool bVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  QAutoMouseHandler *pQVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  int *piVar12;
  undefined1 auStack_38 [8];
  int local_30;
  undefined1 *local_2c;
  
  piVar12 = *(int **)(PTR_PTR_00548684 + 0x2108);
  local_2c = auStack_38;
  while (iVar3 = (*(code *)PTR_read_00548bd0)(param_1,local_2c,8), 0 < iVar3) {
    iVar10 = *(int *)(this + 0xc4);
    if (0 < iVar10) {
      puVar9 = *(undefined4 **)(this + 0x24);
      local_30 = 0;
      iVar4 = puVar9[1];
      pQVar8 = this;
      while( true ) {
        if (param_1 == iVar4) {
          puVar11 = puVar9 + 2;
          (*(code *)PTR_memcpy_0054b4dc)((int)puVar11 + puVar9[10],local_2c,iVar3);
          puVar9[10] = puVar9[10] + iVar3;
          uVar6 = puVar9[0xd];
          while( true ) {
            iVar10 = (**(code **)*puVar9)(puVar9);
            if (iVar10 < 1) break;
            iVar4 = puVar9[10];
            if (iVar10 < iVar4) {
              (*(code *)PTR_memmove_0054e4e8)(puVar11,(int)puVar11 + iVar10,iVar4 - iVar10);
              iVar4 = puVar9[10];
            }
            uVar5 = puVar9[0xd];
            bVar1 = uVar6 != uVar5;
            puVar9[10] = iVar4 - iVar10;
            uVar6 = uVar5;
            if (bVar1) {
              if (((int)puVar9[0xe] < 5) || (0x31 < (int)puVar9[0xf])) {
                puVar9[0xc] = 0;
                puVar9[0xb] = 0;
                if ((uVar5 & 6) != 0) {
                  puVar9[0xf] = puVar9[0xf] + 1;
                }
              }
              else {
                iVar4 = puVar9[0xc];
                iVar10 = puVar9[0xb];
                puVar9[0xc] = 0;
                puVar9[0xb] = 0;
                puVar2 = PTR_LAB_005486f0;
                *piVar12 = *piVar12 + iVar10;
                piVar12[1] = piVar12[1] + iVar4;
                (*(code *)(puVar2 + -0x4780))(piVar12);
                (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar12,puVar9[0xd]);
                uVar6 = puVar9[0xd];
              }
            }
          }
          iVar10 = *(int *)(this + 0xc4);
        }
        local_30 = local_30 + 1;
        if (iVar10 <= local_30) break;
        puVar9 = *(undefined4 **)(pQVar8 + 0x28);
        iVar4 = puVar9[1];
        pQVar8 = pQVar8 + 4;
      }
    }
  }
  iVar3 = *(int *)(this + 0xc4);
  if (0 < iVar3) {
    bVar1 = false;
    iVar10 = 0;
    pQVar8 = this;
    do {
      iVar7 = *(int *)(pQVar8 + 0x24);
      iVar4 = *(int *)(iVar7 + 0x2c);
      if ((iVar4 != 0) || (*(int *)(iVar7 + 0x30) != 0)) {
        if ((*(int *)(iVar7 + 0x38) < 5) || (0x31 < *(int *)(iVar7 + 0x3c))) {
          *(undefined4 *)(iVar7 + 0x30) = 0;
          *(undefined4 *)(iVar7 + 0x2c) = 0;
          if ((*(uint *)(iVar7 + 0x34) & 6) != 0) {
            *(int *)(iVar7 + 0x3c) = *(int *)(iVar7 + 0x3c) + 1;
          }
          iVar3 = *(int *)(this + 0xc4);
        }
        else {
          iVar3 = *(int *)(iVar7 + 0x30);
          *(undefined4 *)(iVar7 + 0x2c) = 0;
          *(undefined4 *)(iVar7 + 0x30) = 0;
          puVar2 = PTR_LAB_005486f0;
          piVar12[1] = piVar12[1] + iVar3;
          *piVar12 = *piVar12 + iVar4;
          (*(code *)(puVar2 + -0x4780))(piVar12);
          (*(code *)PTR_mouseChanged_0054a3b0)(this,piVar12,*(undefined4 *)(iVar7 + 0x34));
          iVar3 = *(int *)(this + 0xc4);
        }
      }
      if ((!bVar1) && (4 < *(int *)(iVar7 + 0x38))) {
        bVar1 = *(int *)(iVar7 + 0x3c) < 0x32;
      }
      iVar10 = iVar10 + 1;
      pQVar8 = pQVar8 + 4;
    } while (iVar10 < iVar3);
    if (bVar1) {
      return;
    }
  }
  if (*(int *)(this + 200) < 2) {
    (*(code *)PTR_closeDevices_0054f098)(this);
    (*(code *)PTR_openDevices_0054e56c)(this);
    *(int *)(this + 200) = *(int *)(this + 200) + 1;
  }
  return;
}


/* ==== QAutoMouseHandler::QAutoMouseHandler @ 00221b04 ==== */

/* QAutoMouseHandler::QAutoMouseHandler() */

void __thiscall QAutoMouseHandler::QAutoMouseHandler(QAutoMouseHandler *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  puVar1 = PTR_QGList_00549770;
  *(undefined **)this = PTR_vtable_0054b268 + 8;
  (*(code *)puVar1)(this + 0xa4);
  puVar1 = PTR_vtable_0054a568;
  this[0xa8] = (QAutoMouseHandler)0x1;
  *(undefined **)(this + 0xa4) = puVar1 + 8;
  *(undefined4 *)(this + 200) = 0;
                    /* WARNING: Could not recover jumptable at 0x00221b78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_openDevices_0054e56c)(this);
  return;
}


/* ==== QWSServer::newMouseHandler @ 00221b80 ==== */

/* QWSServer::newMouseHandler(QString const&) */

undefined4 __thiscall QWSServer::newMouseHandler(QWSServer *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  undefined1 local_48;
  undefined1 local_47;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28 [2];
  
  if ((*(int *)(PTR_PTR_0054867c + 0x3eb4) == 0) && (*(int *)PTR_qt_screen_0054fc1c != 0)) {
    *(undefined4 *)(PTR_PTR_0054867c + 0x3eb4) = 1;
  }
  puVar2 = PTR_shared_null_0054e894;
  local_47 = 0x3a;
  local_48 = 0;
  iVar3 = (*(code *)PTR_find_0054f4c4)(param_1,&local_48,0,1);
  local_28[0] = *(int **)puVar2;
  if (local_28[0] == (int *)0x0) {
    local_2c = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
    local_28[0] = *(int **)puVar2;
    *local_2c = *local_2c + 1;
    if (local_28[0] == (int *)0x0) {
      local_28[0] = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      iVar4 = *local_28[0] + 1;
    }
    else {
      iVar4 = *local_28[0] + 1;
    }
  }
  else {
    iVar4 = *local_28[0];
    *local_28[0] = iVar4 + 1;
    iVar4 = iVar4 + 2;
    local_2c = local_28[0];
  }
  *local_28[0] = iVar4;
  if (iVar3 < 0) {
    (*(code *)PTR_operator__0054cdd4)(&local_2c,param_1);
  }
  else {
    (*(code *)PTR_left_0054d518)(&local_30,param_1,iVar3);
    (*(code *)PTR_operator__0054cdd4)(&local_2c,&local_30);
    iVar4 = *local_30;
    *local_30 = iVar4 + -1;
    if (iVar4 + -1 == 0) {
      if (local_30 == *(int **)puVar2) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR_mid_0054eb40)(&local_34,param_1,iVar3 + 1,0xffffffff);
    (*(code *)PTR_operator__0054cdd4)(local_28,&local_34);
    iVar3 = *local_34;
    *local_34 = iVar3 + -1;
    if (iVar3 + -1 == 0) {
      if (local_34 == *(int **)puVar2) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
  }
  iVar3 = (*(code *)PTR_operator___00548a6c)(&local_2c,PTR_UINT_005486a0 + 0x1d00);
  if ((iVar3 != 0) && (local_28[0][3] == 0)) {
    (*(code *)PTR_operator__005499f0)(local_28,PTR_UINT_005486a0 + 0x2ff0);
  }
  puVar1 = PTR_DAT_00548688;
  iVar3 = 0;
  iVar4 = 0;
  iVar7 = *(int *)(PTR_DAT_00548688 + 0x5670);
  do {
    if (iVar7 == 0) {
switchD_00221f08_default:
      uVar6 = (*(code *)PTR_latin1_0054f874)(param_1);
      (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x30d0,uVar6);
      iVar3 = *local_28[0];
      *local_28[0] = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_28[0] == *(int **)puVar2) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      iVar3 = *local_2c;
      *local_2c = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_2c == *(int **)puVar2) {
          *(undefined4 *)PTR_shared_null_0054e894 = 0;
        }
        (*(code *)PTR_deleteSelf_0054db6c)();
      }
      return 0;
    }
    (*(code *)PTR_QString_0054a6ec)(&local_38);
    iVar7 = (*(code *)PTR_operator___0054c73c)(&local_2c,&local_38);
    iVar5 = *local_38;
    *local_38 = iVar5 + -1;
    if (iVar5 + -1 == 0) {
      if (local_38 == *(int **)puVar2) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    if (iVar7 != 0) {
      uVar8 = *(uint *)(puVar1 + iVar4 + 0x5674);
      if (uVar8 != 0xffffffff) {
        if (uVar8 < 7) {
                    /* WARNING: Could not emulate address calculation at 0x00221ef8 */
                    /* WARNING: Treating indirect jump as call */
          uVar6 = (*(code *)((int)&_gp_1 + *(int *)(PTR_UINT_005486a0 + uVar8 * 4 + 0x3130)))();
          return uVar6;
        }
        goto switchD_00221f08_default;
      }
    }
    iVar3 = iVar3 + 1;
    iVar4 = iVar3 * 8;
    iVar7 = *(int *)(puVar1 + iVar4 + 0x5670);
  } while( true );
}


/* ==== QAutoMouseHandler::QAutoMouseHandler @ 002222a4 ==== */

/* QAutoMouseHandler::QAutoMouseHandler() */

void __thiscall QAutoMouseHandler::QAutoMouseHandler(QAutoMouseHandler *this)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSMouseHandler_005515c0)();
  puVar1 = PTR_QGList_00549770;
  *(undefined **)this = PTR_vtable_0054b268 + 8;
  (*(code *)puVar1)(this + 0xa4);
  puVar1 = PTR_vtable_0054a568;
  this[0xa8] = (QAutoMouseHandler)0x1;
  *(undefined **)(this + 0xa4) = puVar1 + 8;
  *(undefined4 *)(this + 200) = 0;
                    /* WARNING: Could not recover jumptable at 0x00222318. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_openDevices_0054e56c)(this);
  return;
}


/* ==== QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate @ 00222320 ==== */

/* QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate() */

void __thiscall QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate(QVrTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00548e40 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x002223a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::~QTSLibHandlerPrivate @ 002223ac ==== */

/* QTSLibHandlerPrivate::~QTSLibHandlerPrivate() */

void __thiscall QTSLibHandlerPrivate::~QTSLibHandlerPrivate(QTSLibHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_closeTs_00550b38;
  *(undefined **)this = PTR_vtable_0054ee10 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x00222434. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::~QTSLibHandlerPrivate @ 0022243c ==== */

/* QTSLibHandlerPrivate::~QTSLibHandlerPrivate() */

void __thiscall QTSLibHandlerPrivate::~QTSLibHandlerPrivate(QTSLibHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_closeTs_00550b38;
  *(undefined **)this = PTR_vtable_0054ee10 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x002224ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::~QTSLibHandlerPrivate @ 002224b4 ==== */

/* QTSLibHandlerPrivate::~QTSLibHandlerPrivate() */

void __thiscall QTSLibHandlerPrivate::~QTSLibHandlerPrivate(QTSLibHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_closeTs_00550b38;
  *(undefined **)this = PTR_vtable_0054ee10 + 8;
  (*(code *)puVar1)();
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x00222524. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QTPanelHandlerPrivate::~QTPanelHandlerPrivate @ 0022252c ==== */

/* QTPanelHandlerPrivate::~QTPanelHandlerPrivate() */

void __thiscall QTPanelHandlerPrivate::~QTPanelHandlerPrivate(QTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00550508 + 8;
  *(undefined **)(this + 0x70) = puVar2;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x002225c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QTPanelHandlerPrivate::~QTPanelHandlerPrivate @ 002225cc ==== */

/* QTPanelHandlerPrivate::~QTPanelHandlerPrivate() */

void __thiscall QTPanelHandlerPrivate::~QTPanelHandlerPrivate(QTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  puVar1 = PTR__QGArray_0054a964;
  puVar3 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00550508 + 8;
  *(undefined **)(this + 0x70) = puVar3;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar3;
  *(undefined **)this = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x0022264c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QTPanelHandlerPrivate::~QTPanelHandlerPrivate @ 00222654 ==== */

/* QTPanelHandlerPrivate::~QTPanelHandlerPrivate() */

void __thiscall QTPanelHandlerPrivate::~QTPanelHandlerPrivate(QTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  puVar1 = PTR__QGArray_0054a964;
  puVar3 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00550508 + 8;
  *(undefined **)(this + 0x70) = puVar3;
  (*(code *)puVar1)(this + 0x70);
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar3;
  *(undefined **)this = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x002226d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate @ 002228ec ==== */

/* QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate() */

void __thiscall QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate(QVrTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00548e40 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
                    /* WARNING: Could not recover jumptable at 0x00222988. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate @ 00222990 ==== */

/* QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate() */

void __thiscall QVrTPanelHandlerPrivate::~QVrTPanelHandlerPrivate(QVrTPanelHandlerPrivate *this)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_00548e40 + 8;
  if (-1 < *(int *)(this + 0x58)) {
    (*(code *)puVar1)(*(int *)(this + 0x58));
  }
  puVar1 = PTR__QGArray_0054a964;
  puVar2 = PTR_vtable_00551528 + 8;
  *(undefined **)this = PTR_vtable_00549cb0 + 8;
  *(undefined **)(this + 0x40) = puVar2;
  (*(code *)puVar1)(this + 0x40);
                    /* WARNING: Could not recover jumptable at 0x00222a14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSMouseHandler_0054f8cc)(this);
  return;
}


/* ==== QTSLibHandlerPrivate::metaObject @ 00222a74 ==== */

/* QTSLibHandlerPrivate::metaObject() const */

void QTSLibHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054c808)();
  return;
}


/* ==== QTPanelHandlerPrivate::metaObject @ 00222a90 ==== */

/* QTPanelHandlerPrivate::metaObject() const */

void QTPanelHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00549450)();
  return;
}


/* ==== QVrTPanelHandlerPrivate::metaObject @ 00222ac8 ==== */

/* QVrTPanelHandlerPrivate::metaObject() const */

void QVrTPanelHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054eaf4)();
  return;
}


/* ==== QCustomTPanelHandlerPrivate::metaObject @ 00222b00 ==== */

/* QCustomTPanelHandlerPrivate::metaObject() const */

void QCustomTPanelHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054a61c)();
  return;
}


/* ==== QYopyTPanelHandlerPrivate::metaObject @ 00222b1c ==== */

/* QYopyTPanelHandlerPrivate::metaObject() const */

void QYopyTPanelHandlerPrivate::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054977c)();
  return;
}


/* ==== QAutoMouseHandler::metaObject @ 00222b54 ==== */

/* QAutoMouseHandler::metaObject() const */

void QAutoMouseHandler::metaObject(void)

{
                    /* WARNING: Could not recover jumptable at 0x00222b68. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054e480)();
  return;
}


/* ==== QAutoMouseSubHandler_intellimouse::init @ 00222b70 ==== */

/* QAutoMouseSubHandler_intellimouse::init() */

void __thiscall QAutoMouseSubHandler_intellimouse::init(QAutoMouseSubHandler_intellimouse *this)

{
  byte bVar1;
  int iVar2;
  byte abStack_29 [25];
  
  (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 4),2);
  iVar2 = (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 4),PTR_initseq_0055158c,6);
  if (iVar2 == 6) {
    (*(code *)PTR_usleep_00551c64)(10000);
    (*(code *)PTR_tcflush_0054aa0c)(*(undefined4 *)(this + 4),2);
    iVar2 = (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 4),PTR_query_0054afd8,1);
    if (iVar2 == 1) {
      (*(code *)PTR_usleep_00551c64)(10000);
      iVar2 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(this + 4),abStack_29 + 1,0x14);
      if (0 < iVar2) {
        bVar1 = abStack_29[iVar2];
        *(undefined4 *)(this + 0x38) = 10;
        if (bVar1 - 3 < 2) {
          *(undefined4 *)(this + 0x40) = 4;
          return;
        }
        *(undefined4 *)(this + 0x40) = 3;
        return;
      }
    }
  }
  *(undefined4 *)(this + 0x3c) = 100;
  return;
}


/* ==== QAutoMouseSubHandler_intellimouse::tryData @ 00222cf4 ==== */

/* QAutoMouseSubHandler_intellimouse::tryData() */

undefined4 __thiscall
QAutoMouseSubHandler_intellimouse::tryData(QAutoMouseSubHandler_intellimouse *this)

{
  QAutoMouseSubHandler_intellimouse QVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  if (*(int *)(this + 0x28) < *(int *)(this + 0x40)) {
    return 0;
  }
  QVar1 = this[8];
  if (((byte)QVar1 & 8) == 0) goto LAB_00222d20;
  if (((byte)QVar1 & 0x10) == 0) {
    uVar5 = (uint)(byte)this[9];
    if (((byte)QVar1 & 0x20) == 0) goto LAB_00222ddc;
LAB_00222d5c:
    iVar4 = 0x100 - (uint)(byte)this[10];
  }
  else {
    uVar5 = (byte)this[9] - 0x100;
    if (((byte)QVar1 & 0x20) != 0) goto LAB_00222d5c;
LAB_00222ddc:
    iVar4 = -(uint)(byte)this[10];
  }
  iVar3 = *(int *)(this + 0x30);
  iVar2 = *(int *)(this + 0x2c) + uVar5;
  *(int *)(this + 0x2c) = iVar2;
  *(int *)(this + 0x30) = iVar3 + iVar4;
  if (((iVar2 != 0) || (iVar3 + iVar4 != 0)) || (((byte)this[8] & 7) != *(uint *)(this + 0x34))) {
    *(int *)(this + 0x38) = *(int *)(this + 0x38) + 1;
    *(uint *)(this + 0x34) = (byte)this[8] & 7;
    return *(undefined4 *)(this + 0x40);
  }
LAB_00222d20:
  *(int *)(this + 0x3c) = *(int *)(this + 0x3c) + 1;
  return 1;
}


/* ==== QAutoMouseSubHandler_ms::tryData @ 00222de8 ==== */

/* QAutoMouseSubHandler_ms::tryData() */

int __thiscall QAutoMouseSubHandler_ms::tryData(QAutoMouseSubHandler_ms *this)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  uVar2 = (uint)(byte)this[8];
  if (((byte)this[8] & 0x40) == 0) {
    if ((uVar2 == 0x20) && ((*(uint *)(this + 0x34) & 4) != 0)) {
      *(undefined4 *)(this + 0x40) = 1;
      return 1;
    }
    return 1;
  }
  iVar5 = 3;
  if (*(int *)(this + 0x40) == 0) {
    uVar4 = 0;
    if (*(int *)(this + 0x28) < 3) {
      return 0;
    }
  }
  else {
    uVar4 = *(uint *)(this + 0x34) >> 2 & 1;
    iVar5 = uVar4 + 3;
    if (*(int *)(this + 0x28) < iVar5) {
      return 0;
    }
  }
  if (((uVar2 == 0x40) && (*(int *)(this + 0x34) == 0)) && ((*(uint *)(this + 8) & 0xffff00) == 0))
  {
    uVar6 = 4;
  }
  else {
    uVar6 = (int)(uVar2 & 0x20) >> 5 | (int)(uVar2 & 0x10) >> 3;
    if ((uVar4 != 0) && (this[0xb] == (QAutoMouseSubHandler_ms)0x20)) {
      uVar6 = 4;
    }
  }
  if (((byte)this[9] & 0x40) == 0) {
    iVar3 = *(int *)(this + 0x2c) + ((int)(uVar2 << 0x1e) >> 0x18 | (byte)this[9] & 0x3f);
    iVar1 = *(int *)(this + 0x30) + ((int)((uVar2 & 0xc) << 0x1c) >> 0x18 | (byte)this[10] & 0x3f);
    *(int *)(this + 0x30) = iVar1;
    *(int *)(this + 0x2c) = iVar3;
    if (((iVar3 != 0) || (iVar1 != 0)) || (uVar6 != *(uint *)(this + 0x34))) {
      *(uint *)(this + 0x34) = uVar6;
      *(int *)(this + 0x38) = *(int *)(this + 0x38) + 1;
      return iVar5;
    }
  }
  *(int *)(this + 0x3c) = *(int *)(this + 0x3c) + 1;
  return 1;
}


/* ==== QAutoMouseSubHandler_mousesystems::tryData @ 00222fa0 ==== */

/* QAutoMouseSubHandler_mousesystems::tryData() */

undefined4 __thiscall
QAutoMouseSubHandler_mousesystems::tryData(QAutoMouseSubHandler_mousesystems *this)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = 0;
  if (4 < *(int *)(this + 0x28)) {
    uVar2 = 1;
    if (((byte)this[8] & 0xf8) == 0x80) {
      iVar4 = *(int *)(this + 0x30) + ((int)(char)this[0xc] - (int)(char)this[10]);
      *(int *)(this + 0x30) = iVar4;
      iVar3 = (int)(char)this[0xb] + (int)(char)this[9] + *(int *)(this + 0x2c);
      uVar1 = (~(uint)(byte)this[8] & 3) << 1 | (int)(~(uint)(byte)this[8] & 4) >> 2;
      *(int *)(this + 0x2c) = iVar3;
      if (((iVar3 != 0) || (iVar4 != 0)) || (uVar1 != *(uint *)(this + 0x34))) {
        *(uint *)(this + 0x34) = uVar1;
        *(int *)(this + 0x38) = *(int *)(this + 0x38) + 1;
        return 5;
      }
      uVar2 = 1;
      *(int *)(this + 0x3c) = *(int *)(this + 0x3c) + 1;
    }
    else {
      *(int *)(this + 0x3c) = *(int *)(this + 0x3c) + 1;
    }
  }
  return uVar2;
}


/* ==== QAutoMouseSubHandler_serial::initSerial @ 002230f0 ==== */

/* QAutoMouseSubHandler_serial::initSerial() */

void __thiscall QAutoMouseSubHandler_serial::initSerial(QAutoMouseSubHandler_serial *this)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  uint local_68 [4];
  uint local_58 [3];
  undefined4 local_4c;
  undefined1 local_48;
  undefined1 local_43;
  undefined1 local_42;
  
  puVar1 = PTR_UINT_005486a0;
  local_68[0] = *(uint *)(PTR_UINT_005486a0 + 0x317c);
  local_68[1] = *(undefined4 *)(PTR_UINT_005486a0 + 0x3180);
  local_68[2] = *(undefined4 *)(PTR_UINT_005486a0 + 0x3184);
  local_68[3] = *(undefined4 *)(PTR_UINT_005486a0 + 0x3188);
  puVar3 = local_68;
  do {
    uVar2 = *puVar3;
    (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(this + 4),local_58);
    local_58[2] = uVar2 | 0xcc0;
    local_58[0] = 5;
    local_58[1] = 0;
    local_4c = 0;
    local_48 = 0;
    local_42 = 0;
    local_43 = 1;
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(this + 4),0x540e,local_58);
    (*(code *)PTR_write_00550938)(*(undefined4 *)(this + 4),puVar1 + 0x2ef0,2);
    puVar3 = puVar3 + 1;
    (*(code *)PTR_usleep_00551c64)(10000);
  } while (puVar3 != local_58);
  return;
}

