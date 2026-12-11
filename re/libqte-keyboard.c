
/* ==== QWSyopyButtonsHandler::readKeyboardData @ 00214e14 ==== */

/* QWSyopyButtonsHandler::readKeyboardData() */

void QWSyopyButtonsHandler::readKeyboardData(void)

{
  return;
}


/* ==== QWSVr41xxButtonsHandler::readKeyboardData @ 00214e1c ==== */

/* QWSVr41xxButtonsHandler::readKeyboardData() */

void QWSVr41xxButtonsHandler::readKeyboardData(void)

{
  return;
}


/* ==== QWSyopyButtonsHandler::className @ 00214e24 ==== */

/* QWSyopyButtonsHandler::className() const */

undefined * QWSyopyButtonsHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1ac0;
}


/* ==== QWSPC101KeyboardHandler::className @ 00214e54 ==== */

/* QWSPC101KeyboardHandler::className() const */

undefined * QWSPC101KeyboardHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1aec;
}


/* ==== QWSTtyKeyboardHandler::className @ 00214e6c ==== */

/* QWSTtyKeyboardHandler::className() const */

undefined * QWSTtyKeyboardHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1b04;
}


/* ==== QWSSamsungKeypadHandler::className @ 00214e84 ==== */

/* QWSSamsungKeypadHandler::className() const */

undefined * QWSSamsungKeypadHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1b1c;
}


/* ==== QWSUsbKeyboardHandler::className @ 00214e9c ==== */

/* QWSUsbKeyboardHandler::className() const */

undefined * QWSUsbKeyboardHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1b34;
}


/* ==== QWSVr41xxButtonsHandler::className @ 00214eb4 ==== */

/* QWSVr41xxButtonsHandler::className() const */

undefined * QWSVr41xxButtonsHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1b4c;
}


/* ==== QWSVFbKeyboardHandler::className @ 00214ecc ==== */

/* QWSVFbKeyboardHandler::className() const */

undefined * QWSVFbKeyboardHandler::className(void)

{
  return PTR_UINT_005486a0 + 0x1b64;
}


/* ==== QWSVFbKeyboardHandler::staticMetaObject @ 00214efc ==== */

/* QWSVFbKeyboardHandler::staticMetaObject() */

int QWSVFbKeyboardHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_00550de4;
  if (*(int *)PTR_metaObj_00550de4 == 0) {
    (*(code *)PTR_staticMetaObject_00549ac0)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d80);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d84);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x1b64,puVar1 + 0x23b0,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00550de4;
}


/* ==== QWSVr41xxButtonsHandler::staticMetaObject @ 00215034 ==== */

/* QWSVr41xxButtonsHandler::staticMetaObject() */

int QWSVr41xxButtonsHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054a1f0;
  if (*(int *)PTR_metaObj_0054a1f0 == 0) {
    (*(code *)PTR_staticMetaObject_00549ac0)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d88);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d8c);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x1b4c,puVar1 + 0x23b0,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054a1f0;
}


/* ==== QWSPC101KeyboardHandler::staticMetaObject @ 0021516c ==== */

/* QWSPC101KeyboardHandler::staticMetaObject() */

int QWSPC101KeyboardHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  puVar2 = PTR_metaObj_0054c954;
  if (*(int *)PTR_metaObj_0054c954 == 0) {
    (*(code *)PTR_staticMetaObject_00549ac0)();
    uVar3 = (*(code *)PTR_new_metaobject_00551114)
                      (PTR_UINT_005486a0 + 0x1aec,PTR_LAB_0054868c + 0x23b0,0,0,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar2 = uVar3;
    (*(code *)puVar1)(uVar3,0);
    return *(int *)puVar2;
  }
  return *(int *)PTR_metaObj_0054c954;
}


/* ==== QWSUsbKeyboardHandler::staticMetaObject @ 0021521c ==== */

/* QWSUsbKeyboardHandler::staticMetaObject() */

int QWSUsbKeyboardHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054bddc;
  if (*(int *)PTR_metaObj_0054bddc == 0) {
    (*(code *)PTR_staticMetaObject_00548c34)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d90);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d94);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar1 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar2 = PTR_UINT_005486a0;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar1 + 0x1b34,puVar2 + 0x1aec,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054bddc;
}


/* ==== QWSSamsungKeypadHandler::staticMetaObject @ 00215354 ==== */

/* QWSSamsungKeypadHandler::staticMetaObject() */

int QWSSamsungKeypadHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054b2f4;
  if (*(int *)PTR_metaObj_0054b2f4 == 0) {
    (*(code *)PTR_staticMetaObject_00548c34)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d98);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1d9c);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar1 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar2 = PTR_UINT_005486a0;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar1 + 0x1b1c,puVar2 + 0x1aec,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054b2f4;
}


/* ==== QWSTtyKeyboardHandler::staticMetaObject @ 0021548c ==== */

/* QWSTtyKeyboardHandler::staticMetaObject() */

int QWSTtyKeyboardHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_0054e788;
  if (*(int *)PTR_metaObj_0054e788 == 0) {
    (*(code *)PTR_staticMetaObject_00548c34)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1da0);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1da4);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar1 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar2 = PTR_UINT_005486a0;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar1 + 0x1b04,puVar2 + 0x1aec,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_0054e788;
}


/* ==== QWSyopyButtonsHandler::staticMetaObject @ 002155c4 ==== */

/* QWSyopyButtonsHandler::staticMetaObject() */

int QWSyopyButtonsHandler::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  puVar3 = PTR_metaObj_005488c4;
  if (*(int *)PTR_metaObj_005488c4 == 0) {
    (*(code *)PTR_staticMetaObject_00549ac0)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + 0x1db0);
    uVar8 = *(undefined4 *)(PTR_PTR_00548684 + 0x1db4);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar6 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar2 = PTR_UINT_005486a0;
    *puVar5 = PTR_UINT_005486a0 + 0x1b7c;
    puVar4 = PTR_new_metaobject_00551114;
    puVar1 = PTR_LAB_0054868c;
    puVar5[2] = uVar8;
    puVar5[1] = uVar7;
    *puVar6 = 0;
    uVar7 = (*(code *)puVar4)(puVar2 + 0x1ac0,puVar1 + 0x23b0,puVar5,1,0,0,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar6);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_005488c4;
}


/* ==== QWSVFbKeyboardHandler::tr @ 002156fc ==== */

/* QWSVFbKeyboardHandler::tr(char const*, char const*) */

char * QWSVFbKeyboardHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b64,param_2);
  return param_1;
}


/* ==== QWSVFbKeyboardHandler::tr @ 00215758 ==== */

/* QWSVFbKeyboardHandler::tr(char const*) */

QWSVFbKeyboardHandler * __thiscall
QWSVFbKeyboardHandler::tr(QWSVFbKeyboardHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b64,param_1,0);
  return this;
}


/* ==== QWSVr41xxButtonsHandler::tr @ 002157b4 ==== */

/* QWSVr41xxButtonsHandler::tr(char const*, char const*) */

char * QWSVr41xxButtonsHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b4c,param_2);
  return param_1;
}


/* ==== QWSVr41xxButtonsHandler::tr @ 00215810 ==== */

/* QWSVr41xxButtonsHandler::tr(char const*) */

QWSVr41xxButtonsHandler * __thiscall
QWSVr41xxButtonsHandler::tr(QWSVr41xxButtonsHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b4c,param_1,0);
  return this;
}


/* ==== QWSUsbKeyboardHandler::tr @ 0021586c ==== */

/* QWSUsbKeyboardHandler::tr(char const*, char const*) */

char * QWSUsbKeyboardHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b34,param_2);
  return param_1;
}


/* ==== QWSUsbKeyboardHandler::tr @ 002158c8 ==== */

/* QWSUsbKeyboardHandler::tr(char const*) */

QWSUsbKeyboardHandler * __thiscall
QWSUsbKeyboardHandler::tr(QWSUsbKeyboardHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b34,param_1,0);
  return this;
}


/* ==== QWSSamsungKeypadHandler::tr @ 00215924 ==== */

/* QWSSamsungKeypadHandler::tr(char const*, char const*) */

char * QWSSamsungKeypadHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b1c,param_2);
  return param_1;
}


/* ==== QWSSamsungKeypadHandler::tr @ 00215980 ==== */

/* QWSSamsungKeypadHandler::tr(char const*) */

QWSSamsungKeypadHandler * __thiscall
QWSSamsungKeypadHandler::tr(QWSSamsungKeypadHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b1c,param_1,0);
  return this;
}


/* ==== QWSTtyKeyboardHandler::tr @ 002159dc ==== */

/* QWSTtyKeyboardHandler::tr(char const*, char const*) */

char * QWSTtyKeyboardHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b04,param_2);
  return param_1;
}


/* ==== QWSTtyKeyboardHandler::tr @ 00215a38 ==== */

/* QWSTtyKeyboardHandler::tr(char const*) */

QWSTtyKeyboardHandler * __thiscall
QWSTtyKeyboardHandler::tr(QWSTtyKeyboardHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1b04,param_1,0);
  return this;
}


/* ==== QWSPC101KeyboardHandler::tr @ 00215a94 ==== */

/* QWSPC101KeyboardHandler::tr(char const*, char const*) */

char * QWSPC101KeyboardHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1aec,param_2);
  return param_1;
}


/* ==== QWSPC101KeyboardHandler::tr @ 00215af0 ==== */

/* QWSPC101KeyboardHandler::tr(char const*) */

QWSPC101KeyboardHandler * __thiscall
QWSPC101KeyboardHandler::tr(QWSPC101KeyboardHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1aec,param_1,0);
  return this;
}


/* ==== QWSyopyButtonsHandler::tr @ 00215c04 ==== */

/* QWSyopyButtonsHandler::tr(char const*, char const*) */

char * QWSyopyButtonsHandler::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1ac0,param_2);
  return param_1;
}


/* ==== QWSyopyButtonsHandler::tr @ 00215c60 ==== */

/* QWSyopyButtonsHandler::tr(char const*) */

QWSyopyButtonsHandler * __thiscall
QWSyopyButtonsHandler::tr(QWSyopyButtonsHandler *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_UINT_005486a0 + 0x1ac0,param_1,0);
  return this;
}


/* ==== QWSyopyButtonsHandler::initMetaObject @ 00215cbc ==== */

/* QWSyopyButtonsHandler::initMetaObject() */

void QWSyopyButtonsHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_005488c4 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054f178)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x23b0), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1ac0,puVar1 + 0x23b0);
  }
                    /* WARNING: Could not recover jumptable at 0x00215d48. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00548d94)();
  return;
}


/* ==== QWSVFbKeyboardHandler::readKeyboardData @ 00215ea4 ==== */

/* QWSVFbKeyboardHandler::readKeyboardData() */

void __thiscall QWSVFbKeyboardHandler::readKeyboardData(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined1 *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  undefined1 uVar12;
  
  puVar1 = PTR_PTR_0054867c;
  iVar5 = *(int *)(this + 0x2c);
  while (iVar5 = (*(code *)PTR_read_00548bd0)
                           (*(undefined4 *)(puVar1 + -0x7c70),iVar5 + *(int *)(this + 0x34),
                            *(int *)(this + 0x30) - iVar5), puVar3 = PTR_qApp_0054b4d4,
        puVar2 = PTR_UINT_005486a0, 0 < iVar5) {
    iVar5 = *(int *)(this + 0x2c) + iVar5;
    *(int *)(this + 0x2c) = iVar5;
  }
  iVar11 = 0;
  iVar5 = *(int *)(this + 0x2c);
  while (0xb < iVar5) {
    puVar10 = (uint *)(iVar11 + *(int *)(this + 0x34));
    uVar7 = *puVar10;
    if (uVar7 == 0) {
      uVar9 = puVar10[1];
      if (uVar9 == 0) {
        if ((char)puVar10[2] == '\0') {
          uVar12 = 0;
        }
        else {
          (*(code *)PTR_qWarning_0054a494)(puVar2 + 0x1ba0);
          (*(code *)PTR_quit_0054a770)(*(undefined4 *)puVar3);
          uVar7 = *puVar10;
          uVar9 = puVar10[1];
          uVar12 = (undefined1)puVar10[2];
        }
      }
      else {
        uVar12 = (undefined1)puVar10[2];
      }
    }
    else {
      uVar9 = puVar10[1];
      uVar12 = (undefined1)puVar10[2];
    }
    (**(code **)(*(int *)this + 0x3c))
              (this,uVar7 & 0xffff,uVar7 >> 0x10,uVar9,uVar12,*(undefined1 *)((int)puVar10 + 9));
    iVar11 = iVar11 + 0xc;
    iVar5 = *(int *)(this + 0x2c) - iVar11;
  }
  if (0 < iVar5) {
    iVar8 = 0;
    do {
      puVar6 = (undefined1 *)(iVar11 + *(int *)(this + 0x34) + iVar8);
      puVar4 = (undefined1 *)(*(int *)(this + 0x34) + iVar8);
      iVar8 = iVar8 + 1;
      *puVar4 = *puVar6;
    } while (iVar8 != iVar5);
  }
  *(int *)(this + 0x2c) = iVar5;
  return;
}


/* ==== QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler @ 0021605c ==== */

/* QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler() */

void __thiscall QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler(QWSVr41xxButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_0054aec4 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x002160d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler @ 002160e8 ==== */

/* QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler() */

void __thiscall QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler(QWSPC101KeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  QWSPC101KeyboardHandler *pQVar3;
  
  puVar2 = PTR__QWSKeyboardHandler_0054bfbc;
  puVar1 = PTR_PTR_0054867c;
  pQVar3 = *(QWSPC101KeyboardHandler **)(PTR_PTR_0054867c + 0x3e4c);
  *(undefined **)this = PTR_vtable_00551560 + 8;
  if (this == pQVar3) {
    *(undefined4 *)(puVar1 + 0x3e4c) = 0;
    (*(code *)puVar2)();
                    /* WARNING: Could not recover jumptable at 0x00216164. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_operator_delete_0054f0c8)(this);
    return;
  }
  (*(code *)puVar2)();
                    /* WARNING: Could not recover jumptable at 0x00216140. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler @ 0021616c ==== */

/* QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler() */

void __thiscall QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler(QWSPC101KeyboardHandler *this)

{
  undefined *puVar1;
  undefined *UNRECOVERED_JUMPTABLE_00;
  QWSPC101KeyboardHandler *pQVar2;
  
  UNRECOVERED_JUMPTABLE_00 = PTR__QWSKeyboardHandler_0054bfbc;
  puVar1 = PTR_PTR_0054867c;
  pQVar2 = *(QWSPC101KeyboardHandler **)(PTR_PTR_0054867c + 0x3e4c);
  *(undefined **)this = PTR_vtable_00551560 + 8;
  if (this == pQVar2) {
                    /* WARNING: Could not recover jumptable at 0x0021619c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    *(undefined4 *)(puVar1 + 0x3e4c) = 0;
    (*(code *)UNRECOVERED_JUMPTABLE_00)();
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00216194. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE_00)();
  return;
}


/* ==== QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler @ 002161a4 ==== */

/* QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler() */

void __thiscall QWSPC101KeyboardHandler::~QWSPC101KeyboardHandler(QWSPC101KeyboardHandler *this)

{
  undefined *puVar1;
  undefined *UNRECOVERED_JUMPTABLE_00;
  QWSPC101KeyboardHandler *pQVar2;
  
  UNRECOVERED_JUMPTABLE_00 = PTR__QWSKeyboardHandler_0054bfbc;
  puVar1 = PTR_PTR_0054867c;
  pQVar2 = *(QWSPC101KeyboardHandler **)(PTR_PTR_0054867c + 0x3e4c);
  *(undefined **)this = PTR_vtable_00551560 + 8;
  if (this == pQVar2) {
                    /* WARNING: Could not recover jumptable at 0x002161d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    *(undefined4 *)(puVar1 + 0x3e4c) = 0;
    (*(code *)UNRECOVERED_JUMPTABLE_00)();
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x002161cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE_00)();
  return;
}


/* ==== QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler @ 002161dc ==== */

/* QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler() */

void __thiscall QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler(QWSUsbKeyboardHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054c01c + 8;
  (*(code *)puVar1)(*(undefined4 *)(this + 0x3c));
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
                    /* WARNING: Could not recover jumptable at 0x00216240. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler @ 00216248 ==== */

/* QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler() */

void __thiscall QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler(QWSUsbKeyboardHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054c01c + 8;
  (*(code *)puVar1)(*(undefined4 *)(this + 0x3c));
                    /* WARNING: Could not recover jumptable at 0x00216294. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler @ 0021629c ==== */

/* QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler() */

void __thiscall QWSUsbKeyboardHandler::~QWSUsbKeyboardHandler(QWSUsbKeyboardHandler *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_close_00550684;
  *(undefined **)this = PTR_vtable_0054c01c + 8;
  (*(code *)puVar1)(*(undefined4 *)(this + 0x3c));
                    /* WARNING: Could not recover jumptable at 0x002162e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler @ 002162f0 ==== */

/* QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler() */

void __thiscall QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler(QWSSamsungKeypadHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_close_00550684;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054a1a4 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3);
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
                    /* WARNING: Could not recover jumptable at 0x00216370. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler @ 00216378 ==== */

/* QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler() */

void __thiscall QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler(QWSSamsungKeypadHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_close_00550684;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054a1a4 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3);
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
                    /* WARNING: Could not recover jumptable at 0x002163e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler @ 002163ec ==== */

/* QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler() */

void __thiscall QWSSamsungKeypadHandler::~QWSSamsungKeypadHandler(QWSSamsungKeypadHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_close_00550684;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054a1a4 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3);
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
                    /* WARNING: Could not recover jumptable at 0x00216458. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSyopyButtonsHandler::QWSyopyButtonsHandler @ 00216460 ==== */

/* QWSyopyButtonsHandler::QWSyopyButtonsHandler() */

void __thiscall QWSyopyButtonsHandler::QWSyopyButtonsHandler(QWSyopyButtonsHandler *this)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  puVar1 = PTR_makeSharedNull_0054e1b0;
  piVar3 = *(int **)PTR_shared_null_0054e894;
  *(undefined **)this = PTR_vtable_00550548 + 8;
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)(*(code *)puVar1)();
    iVar2 = *piVar3;
    *(int **)(this + 0x24) = piVar3;
    *piVar3 = iVar2 + 1;
    return;
  }
  iVar2 = *piVar3;
  *(int **)(this + 0x24) = piVar3;
  *piVar3 = iVar2 + 1;
  return;
}


/* ==== QWSPC101KeyboardHandler::QWSPC101KeyboardHandler @ 00216504 ==== */

/* QWSPC101KeyboardHandler::QWSPC101KeyboardHandler(bool) */

void __thiscall
QWSPC101KeyboardHandler::QWSPC101KeyboardHandler(QWSPC101KeyboardHandler *this,bool param_1)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  this[0x24] = (QWSPC101KeyboardHandler)param_1;
  puVar1 = PTR_vtable_00551560 + 8;
  *(QWSPC101KeyboardHandler **)(PTR_PTR_0054867c + 0x3e4c) = this;
  *(undefined **)this = puVar1;
  this[0x25] = (QWSPC101KeyboardHandler)0x0;
  this[0x26] = (QWSPC101KeyboardHandler)0x0;
  this[0x27] = (QWSPC101KeyboardHandler)0x0;
  *(undefined4 *)(this + 0x2c) = 0;
  *(undefined4 *)(this + 0x34) = 0;
  *(undefined4 *)(this + 0x38) = 0;
  this[0x28] = (QWSPC101KeyboardHandler)0x0;
  return;
}


/* ==== QWSPC101KeyboardHandler::QWSPC101KeyboardHandler @ 00216580 ==== */

/* QWSPC101KeyboardHandler::QWSPC101KeyboardHandler(bool) */

void __thiscall
QWSPC101KeyboardHandler::QWSPC101KeyboardHandler(QWSPC101KeyboardHandler *this,bool param_1)

{
  undefined *puVar1;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  this[0x24] = (QWSPC101KeyboardHandler)param_1;
  puVar1 = PTR_vtable_00551560 + 8;
  *(QWSPC101KeyboardHandler **)(PTR_PTR_0054867c + 0x3e4c) = this;
  *(undefined **)this = puVar1;
  this[0x25] = (QWSPC101KeyboardHandler)0x0;
  this[0x26] = (QWSPC101KeyboardHandler)0x0;
  this[0x27] = (QWSPC101KeyboardHandler)0x0;
  *(undefined4 *)(this + 0x2c) = 0;
  *(undefined4 *)(this + 0x34) = 0;
  *(undefined4 *)(this + 0x38) = 0;
  this[0x28] = (QWSPC101KeyboardHandler)0x0;
  return;
}


/* ==== QWSPC101KeyboardHandler::restoreLeds @ 002165fc ==== */

/* QWSPC101KeyboardHandler::restoreLeds() */

void __thiscall QWSPC101KeyboardHandler::restoreLeds(QWSPC101KeyboardHandler *this)

{
  byte local_10 [8];
  
  (*(code *)PTR_ioctl_0054a324)(0,0x4b31,local_10);
  local_10[0] = local_10[0] & 0xfb;
  if (this[0x28] != (QWSPC101KeyboardHandler)0x0) {
    local_10[0] = local_10[0] | 4;
  }
  (*(code *)PTR_ioctl_0054a324)(0,0x4b32,(int)(char)local_10[0]);
  return;
}


/* ==== QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler @ 002166b8 ==== */

/* QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler() */

void __thiscall QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler(QWSTtyKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_ioctl_0054a324;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_00550eec + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3,0x4b45,1);
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(puVar1 + -0x7c70),0x540e,this + 0x3c);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(puVar1 + -0x7c70));
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
                    /* WARNING: Could not recover jumptable at 0x00216770. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler @ 00216778 ==== */

/* QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler() */

void __thiscall QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler(QWSTtyKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_ioctl_0054a324;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_00550eec + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3,0x4b45,1);
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(puVar1 + -0x7c70),0x540e,this + 0x3c);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(puVar1 + -0x7c70));
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
                    /* WARNING: Could not recover jumptable at 0x0021681c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler @ 00216824 ==== */

/* QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler() */

void __thiscall QWSTtyKeyboardHandler::~QWSTtyKeyboardHandler(QWSTtyKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_ioctl_0054a324;
  puVar1 = PTR_PTR_0054867c;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_00550eec + 8;
  if (-1 < iVar3) {
    (*(code *)puVar2)(iVar3,0x4b45,1);
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(puVar1 + -0x7c70),0x540e,this + 0x3c);
    (*(code *)PTR_close_00550684)(*(undefined4 *)(puVar1 + -0x7c70));
    *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  }
                    /* WARNING: Could not recover jumptable at 0x002168c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSPC101KeyboardHandler_00550d80)(this);
  return;
}


/* ==== QWSTtyKeyboardHandler::QWSTtyKeyboardHandler @ 002168d0 ==== */

/* QWSTtyKeyboardHandler::QWSTtyKeyboardHandler(QString const&) */

void __thiscall
QWSTtyKeyboardHandler::QWSTtyKeyboardHandler(QWSTtyKeyboardHandler *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  ushort local_58 [3];
  undefined1 local_52 [2];
  undefined2 local_50;
  undefined2 local_4e;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_33;
  undefined1 local_32;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,0);
  iVar4 = *(int *)(*(int *)param_1 + 0xc);
  *(undefined **)this = PTR_vtable_00550eec + 8;
  if (iVar4 == 0) {
    puVar2 = PTR_UINT_005486a0 + -0x50c;
  }
  else {
    puVar2 = (undefined *)(*(code *)PTR_latin1_0054f874)(param_1);
  }
  puVar1 = PTR_PTR_0054867c;
  iVar4 = (*(code *)PTR_open_0054ad24)(puVar2,0x82,0);
  *(int *)(puVar1 + -0x7c70) = iVar4;
  if (-1 < iVar4) {
    uVar3 = (*(code *)PTR_operator_new_00549ef4)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)(uVar3,*(undefined4 *)(puVar1 + -0x7c70),0,this,0);
    (*(code *)PTR_connect_00550130)
              (uVar3,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
    (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(puVar1 + -0x7c70),this + 0x3c);
    (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(puVar1 + -0x7c70),&local_48);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x4b45,0);
    local_40 = 0xb0;
    local_48 = 5;
    local_44 = 0;
    local_3c = 0;
    local_32 = 0;
    local_33 = 1;
    (*(code *)PTR_cfsetispeed_0054a404)(&local_48,0x2580);
    (*(code *)PTR_cfsetospeed_0054fec8)(&local_48,0x2580);
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(puVar1 + -0x7c70),0x540e,&local_48);
    (*(code *)PTR_signal_00550308)(0x11,PTR_LAB_005486ec + 0x6b1c);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5601,local_52);
    local_52[0] = 1;
    local_4e = 0x11;
    local_50 = 0x11;
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5602,local_52);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5603,local_58);
    *(uint *)(PTR_PTR_0054867c + 0x3e48) = (uint)local_58[0];
  }
  return;
}


/* ==== vtSwitchHandler @ 00216b1c ==== */

/* vtSwitchHandler(int) */

void vtSwitchHandler(int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar3 = PTR_qwsServer_00550120;
  puVar1 = PTR_PTR_0054867c;
  if (PTR_PTR_0054867c[-0x7c6c] == '\0') {
    iVar4 = (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),0x5605,2);
    if (iVar4 == 0) {
      (*(code *)PTR_enablePainting_0054c4f8)(*(undefined4 *)puVar3,1);
      puVar2 = PTR_qt_screen_0054fc1c;
      puVar1[-0x7c6c] = 1;
      (**(code **)(**(int **)puVar2 + 0x30))();
      (*(code *)PTR_openMouse_00551984)(*(undefined4 *)puVar3);
      (*(code *)PTR_refresh_0054dd5c)(*(undefined4 *)puVar3);
                    /* WARNING: Could not recover jumptable at 0x00216ce8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_signal_00550308)(0x11,PTR_LAB_005486ec + 0x6b1c);
      return;
    }
  }
  else {
    (*(code *)PTR_enablePainting_0054c4f8)(*(undefined4 *)PTR_qwsServer_00550120,0);
    (**(code **)(**(int **)PTR_qt_screen_0054fc1c + 0x2c))();
    iVar4 = (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),0x5605,1);
    puVar2 = PTR_closeMouse_00551c10;
    if (iVar4 == 0) {
      uVar5 = *(undefined4 *)puVar3;
      puVar1[-0x7c6c] = 0;
      (*(code *)puVar2)(uVar5);
    }
    else {
      (*(code *)PTR_enablePainting_0054c4f8)(*(undefined4 *)puVar3,1);
    }
    (*(code *)PTR_usleep_00551c64)(200000);
  }
                    /* WARNING: Could not recover jumptable at 0x00216c28. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_signal_00550308)(0x11,PTR_LAB_005486ec + 0x6b1c);
  return;
}


/* ==== QWSTtyKeyboardHandler::QWSTtyKeyboardHandler @ 00216d38 ==== */

/* QWSTtyKeyboardHandler::QWSTtyKeyboardHandler(QString const&) */

void __thiscall
QWSTtyKeyboardHandler::QWSTtyKeyboardHandler(QWSTtyKeyboardHandler *this,QString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  ushort local_58 [3];
  undefined1 local_52 [2];
  undefined2 local_50;
  undefined2 local_4e;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_33;
  undefined1 local_32;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,0);
  iVar4 = *(int *)(*(int *)param_1 + 0xc);
  *(undefined **)this = PTR_vtable_00550eec + 8;
  if (iVar4 == 0) {
    puVar2 = PTR_UINT_005486a0 + -0x50c;
  }
  else {
    puVar2 = (undefined *)(*(code *)PTR_latin1_0054f874)(param_1);
  }
  puVar1 = PTR_PTR_0054867c;
  iVar4 = (*(code *)PTR_open_0054ad24)(puVar2,0x82,0);
  *(int *)(puVar1 + -0x7c70) = iVar4;
  if (-1 < iVar4) {
    uVar3 = (*(code *)PTR_operator_new_00549ef4)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)(uVar3,*(undefined4 *)(puVar1 + -0x7c70),0,this,0);
    (*(code *)PTR_connect_00550130)
              (uVar3,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
    (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(puVar1 + -0x7c70),this + 0x3c);
    (*(code *)PTR_tcgetattr_00548bdc)(*(undefined4 *)(puVar1 + -0x7c70),&local_48);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x4b45,0);
    local_40 = 0xb0;
    local_48 = 5;
    local_44 = 0;
    local_3c = 0;
    local_32 = 0;
    local_33 = 1;
    (*(code *)PTR_cfsetispeed_0054a404)(&local_48,0x2580);
    (*(code *)PTR_cfsetospeed_0054fec8)(&local_48,0x2580);
    (*(code *)PTR_tcsetattr_0054f778)(*(undefined4 *)(puVar1 + -0x7c70),0x540e,&local_48);
    (*(code *)PTR_signal_00550308)(0x11,PTR_LAB_005486ec + 0x6b1c);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5601,local_52);
    local_52[0] = 1;
    local_4e = 0x11;
    local_50 = 0x11;
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5602,local_52);
    (*(code *)PTR_ioctl_0054a324)(*(undefined4 *)(puVar1 + -0x7c70),0x5603,local_58);
    *(uint *)(PTR_PTR_0054867c + 0x3e48) = (uint)local_58[0];
  }
  return;
}


/* ==== QWSUsbKeyboardHandler::QWSUsbKeyboardHandler @ 00216f84 ==== */

/* QWSUsbKeyboardHandler::QWSUsbKeyboardHandler(QString const&, bool) */

void __thiscall
QWSUsbKeyboardHandler::QWSUsbKeyboardHandler
          (QWSUsbKeyboardHandler *this,QString *param_1,bool param_2)

{
  code *pcVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,param_2);
  puVar3 = PTR_latin1_0054f874;
  puVar2 = PTR_vtable_0054c01c;
  iVar5 = *(int *)(*(int *)param_1 + 0xc);
  puVar6 = PTR_UINT_005486a0 + 0x1bec;
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined **)this = puVar2 + 8;
  if (iVar5 == 0) {
    iVar5 = (*(code *)PTR_open_0054ad24)(puVar6,0,0);
    pcVar1 = (code *)PTR_operator_new_00549ef4;
    *(int *)(this + 0x3c) = iVar5;
  }
  else {
    uVar4 = (*(code *)puVar3)(param_1);
    iVar5 = (*(code *)PTR_open_0054ad24)(uVar4,0,0);
    pcVar1 = (code *)PTR_operator_new_00549ef4;
    *(int *)(this + 0x3c) = iVar5;
  }
  if (iVar5 < 0) {
    return;
  }
  uVar4 = (*pcVar1)(0x30);
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar4,*(undefined4 *)(this + 0x3c),0,this,0);
                    /* WARNING: Could not recover jumptable at 0x00217068. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_connect_00550130)(uVar4,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
  return;
}


/* ==== QWSUsbKeyboardHandler::QWSUsbKeyboardHandler @ 002170bc ==== */

/* QWSUsbKeyboardHandler::QWSUsbKeyboardHandler(QString const&, bool) */

void __thiscall
QWSUsbKeyboardHandler::QWSUsbKeyboardHandler
          (QWSUsbKeyboardHandler *this,QString *param_1,bool param_2)

{
  code *pcVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,param_2);
  puVar3 = PTR_latin1_0054f874;
  puVar2 = PTR_vtable_0054c01c;
  iVar5 = *(int *)(*(int *)param_1 + 0xc);
  puVar6 = PTR_UINT_005486a0 + 0x1bec;
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined **)this = puVar2 + 8;
  if (iVar5 == 0) {
    iVar5 = (*(code *)PTR_open_0054ad24)(puVar6,0,0);
    pcVar1 = (code *)PTR_operator_new_00549ef4;
    *(int *)(this + 0x3c) = iVar5;
  }
  else {
    uVar4 = (*(code *)puVar3)(param_1);
    iVar5 = (*(code *)PTR_open_0054ad24)(uVar4,0,0);
    pcVar1 = (code *)PTR_operator_new_00549ef4;
    *(int *)(this + 0x3c) = iVar5;
  }
  if (iVar5 < 0) {
    return;
  }
  uVar4 = (*pcVar1)(0x30);
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar4,*(undefined4 *)(this + 0x3c),0,this,0);
                    /* WARNING: Could not recover jumptable at 0x002171a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_connect_00550130)(uVar4,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
  return;
}


/* ==== QWSSamsungKeypadHandler::QWSSamsungKeypadHandler @ 002171f4 ==== */

/* QWSSamsungKeypadHandler::QWSSamsungKeypadHandler(QString const&) */

void __thiscall
QWSSamsungKeypadHandler::QWSSamsungKeypadHandler(QWSSamsungKeypadHandler *this,QString *param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,0);
  puVar1 = PTR_latin1_0054f874;
  iVar3 = *(int *)(*(int *)param_1 + 0xc);
  puVar4 = PTR_UINT_005486a0 + 0x1c00;
  *(undefined **)this = PTR_vtable_0054a1a4 + 8;
  if (iVar3 != 0) {
    puVar4 = (undefined *)(*(code *)puVar1)(param_1);
  }
  puVar1 = PTR_PTR_0054867c;
  iVar3 = (*(code *)PTR_open_0054ad24)(puVar4,0,0);
  *(int *)(puVar1 + -0x7c70) = iVar3;
  if (iVar3 < 0) {
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x1c10);
    if (*(int *)(puVar1 + -0x7c70) < 0) {
      return;
    }
  }
  uVar2 = (*(code *)PTR_operator_new_00549ef4)(0x30);
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar2,*(undefined4 *)(puVar1 + -0x7c70),0,this,0);
                    /* WARNING: Could not recover jumptable at 0x002172f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_connect_00550130)(uVar2,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
  return;
}


/* ==== QWSSamsungKeypadHandler::QWSSamsungKeypadHandler @ 0021733c ==== */

/* QWSSamsungKeypadHandler::QWSSamsungKeypadHandler(QString const&) */

void __thiscall
QWSSamsungKeypadHandler::QWSSamsungKeypadHandler(QWSSamsungKeypadHandler *this,QString *param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  
  (*(code *)PTR_QWSPC101KeyboardHandler_0054dffc)(this,0);
  puVar1 = PTR_latin1_0054f874;
  iVar3 = *(int *)(*(int *)param_1 + 0xc);
  puVar4 = PTR_UINT_005486a0 + 0x1c00;
  *(undefined **)this = PTR_vtable_0054a1a4 + 8;
  if (iVar3 != 0) {
    puVar4 = (undefined *)(*(code *)puVar1)(param_1);
  }
  puVar1 = PTR_PTR_0054867c;
  iVar3 = (*(code *)PTR_open_0054ad24)(puVar4,0,0);
  *(int *)(puVar1 + -0x7c70) = iVar3;
  if (iVar3 < 0) {
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x1c10);
    if (*(int *)(puVar1 + -0x7c70) < 0) {
      return;
    }
  }
  uVar2 = (*(code *)PTR_operator_new_00549ef4)(0x30);
  (*(code *)PTR_QSocketNotifier_0054a20c)(uVar2,*(undefined4 *)(puVar1 + -0x7c70),0,this,0);
                    /* WARNING: Could not recover jumptable at 0x00217438. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_connect_00550130)(uVar2,PTR_UINT_005486a0 + 0x1bc8,this,PTR_UINT_005486a0 + 0x1bd8);
  return;
}


/* ==== QWSSamsungKeypadHandler::readKeyboardData @ 00217484 ==== */

/* QWSSamsungKeypadHandler::readKeyboardData() */

void __thiscall QWSSamsungKeypadHandler::readKeyboardData(QWSSamsungKeypadHandler *this)

{
  uint uVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  undefined2 local_18;
  short local_16;
  
  uVar1 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),&local_18,4);
  if (uVar1 < 4) {
    (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x1c30);
    return;
  }
  if (*(int *)(PTR_PTR_0054867c + 0x3e44) == 0) {
    uVar3 = 0;
  }
  else {
    puVar2 = (undefined2 *)
             (*(code *)PTR_look_int_0054c4c0)(*(int *)(PTR_PTR_0054867c + 0x3e44),local_18,0,0);
    uVar3 = 0;
    if (puVar2 != (undefined2 *)0x0) {
      uVar3 = puVar2[2];
      local_18 = *puVar2;
    }
  }
  (**(code **)(*(int *)this + 0x3c))(this,uVar3,local_18,0,local_16 != 0,0);
  return;
}


/* ==== QWSPC101KeyboardHandler::doKey @ 00217578 ==== */

/* QWSPC101KeyboardHandler::doKey(unsigned char) */

void __thiscall QWSPC101KeyboardHandler::doKey(QWSPC101KeyboardHandler *this,uchar param_1)

{
  undefined2 uVar1;
  bool bVar2;
  undefined *puVar3;
  int *piVar4;
  bool bVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  QWSPC101KeyboardHandler QVar11;
  QWSPC101KeyboardHandler QVar12;
  QWSPC101KeyboardHandler QVar13;
  byte bVar14;
  byte local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  
  uVar9 = (uint)param_1;
  if (uVar9 == 0xe0) {
LAB_00217864:
    uVar9 = uVar9 & 0x7f;
    bVar14 = 1;
    if (uVar9 != 0x48) goto LAB_002175e4;
LAB_00217874:
    iVar7 = *(int *)(this + 0x2c);
    uVar9 = 0x67;
    if (iVar7 != 1) goto LAB_00217610;
LAB_00217884:
    iVar7 = 1;
    if (*(int *)(PTR_PTR_0054867c + 0x3e44) == 0) {
LAB_00217a3c:
      uVar8 = uVar9 - 0x1c & 0xff;
      if (uVar8 < 0x42) {
                    /* WARNING: Could not emulate address calculation at 0x00217a5c */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int)&_gp_1 + *(int *)(PTR_UINT_005486a0 + uVar8 * 4 + 0x1e10)))();
        return;
      }
switchD_00217a6c_default:
      piVar4 = (int *)0x0;
      iVar10 = 0xffff;
LAB_00217668:
      if (iVar7 == 1) goto LAB_002178d4;
LAB_00217674:
      if ((uVar9 != 0x37) && (bVar5 = false, 0xc < (uVar9 - 0x47 & 0xff))) goto LAB_00217690;
    }
    else {
      piVar4 = (int *)(*(code *)PTR_look_int_0054c4c0)
                                (*(int *)(PTR_PTR_0054867c + 0x3e44),uVar9 + 0xe000,0,0);
      if (piVar4 == (int *)0x0) {
        iVar7 = *(int *)(this + 0x2c);
        goto LAB_00217a3c;
      }
      iVar10 = *piVar4;
      if (*(int *)(this + 0x2c) != 1) goto LAB_00217674;
LAB_002178d4:
      if ((uVar9 != 0x35) && (bVar5 = false, uVar9 != 0x1c)) goto LAB_00217690;
    }
    bVar5 = true;
  }
  else {
    if (uVar9 == 0xe1) {
      *(undefined4 *)(this + 0x2c) = 2;
      return;
    }
    if ((char)param_1 < '\0') goto LAB_00217864;
    bVar14 = 0;
    if (uVar9 == 0x48) goto LAB_00217874;
LAB_002175e4:
    if (uVar9 == 0x4b) {
      uVar9 = 0x69;
    }
    else if (uVar9 == 0x4d) {
      uVar9 = 0x6a;
    }
    else if (uVar9 == 0x50) {
      uVar9 = 0x6c;
    }
    iVar7 = *(int *)(this + 0x2c);
    if (iVar7 == 1) goto LAB_00217884;
LAB_00217610:
    if (iVar7 != 2) {
      if ((*(int *)(PTR_PTR_0054867c + 0x3e44) == 0) ||
         (piVar4 = (int *)(*(code *)PTR_look_int_0054c4c0)
                                    (*(int *)(PTR_PTR_0054867c + 0x3e44),uVar9,0,0),
         piVar4 == (int *)0x0)) {
        if ((char)uVar9 < '\0') {
          iVar7 = *(int *)(this + 0x2c);
          goto switchD_00217a6c_default;
        }
        iVar7 = (*(code *)PTR_keyMap_0054cc7c)();
        piVar4 = (int *)(iVar7 + uVar9 * 0xc);
        iVar10 = 0xffff;
        if (piVar4 != (int *)0x0) goto LAB_00217650;
        iVar7 = *(int *)(this + 0x2c);
      }
      else {
LAB_00217650:
        iVar10 = *piVar4;
        if ((iVar10 == 0x1001) && (this[0x25] != (QWSPC101KeyboardHandler)0x0)) {
          iVar7 = *(int *)(this + 0x2c);
          iVar10 = 0x1002;
        }
        else {
          iVar7 = *(int *)(this + 0x2c);
        }
      }
      goto LAB_00217668;
    }
    if (uVar9 == 0x1d) {
      return;
    }
    bVar5 = false;
    iVar7 = 2;
    if (uVar9 != 0x45) goto switchD_00217a6c_default;
    piVar4 = (int *)0x0;
    iVar10 = 0x1008;
  }
LAB_00217690:
  puVar3 = PTR_ioctl_0054a324;
  if ((this[0x27] != (QWSPC101KeyboardHandler)0x0) && (this[0x26] != (QWSPC101KeyboardHandler)0x0))
  {
    if (iVar10 < 0x1030) {
      if (iVar10 == 0x1012) {
        if (*(int *)(PTR_PTR_0054867c + 0x3e48) < 3) {
          iVar7 = 1;
        }
        else {
          iVar7 = *(int *)(PTR_PTR_0054867c + 0x3e48) + -1;
joined_r0x00217db8:
          if (iVar7 == 0) goto LAB_00217b70;
        }
      }
      else {
        if (iVar10 != 0x1014) goto LAB_00217b70;
        if (*(int *)(PTR_PTR_0054867c + 0x3e48) < 9) {
          iVar7 = *(int *)(PTR_PTR_0054867c + 0x3e48) + 1;
          goto joined_r0x00217db8;
        }
        iVar7 = 10;
      }
LAB_002179e0:
      if (bVar14 == 0) {
        uVar6 = *(undefined4 *)(PTR_PTR_0054867c + -0x7c70);
        this[0x26] = (QWSPC101KeyboardHandler)0x0;
        this[0x27] = (QWSPC101KeyboardHandler)0x0;
        (*(code *)puVar3)(uVar6,0x5606,iVar7);
        return;
      }
LAB_00217b70:
      if (iVar10 != 0x1003) goto LAB_002176b4;
      (*(code *)PTR_quit_0054a770)(*(undefined4 *)PTR_qApp_0054b4d4);
    }
    else {
      iVar7 = iVar10 + -0x102f;
      if (iVar10 < 0x103a) {
        if (iVar7 != 0) goto LAB_002179e0;
        goto LAB_00217b70;
      }
    }
LAB_002176d4:
    if (piVar4 == (int *)0x0) goto LAB_00217984;
LAB_002176dc:
    QVar12 = this[0x25];
    QVar13 = this[0x26];
    QVar11 = this[0x27];
    if (QVar12 == (QWSPC101KeyboardHandler)0x0) {
      if (this[0x28] != (QWSPC101KeyboardHandler)0x0) {
        iVar7 = (*(code *)PTR_keyMap_0054cc7c)();
        uVar1 = *(undefined2 *)(uVar9 * 0xc + iVar7 + 4);
        local_2e = (undefined1)uVar1;
        local_2f = (undefined1)((ushort)uVar1 >> 8);
        iVar7 = (*(code *)PTR_isLetter_0054dcec)(&local_2f);
        if (iVar7 != 0) goto LAB_0021794c;
      }
      bVar2 = false;
      if (QVar11 == (QWSPC101KeyboardHandler)0x0) goto LAB_00217954;
LAB_00217708:
      uVar9 = (uint)*(ushort *)(piVar4 + 2);
    }
    else {
LAB_0021794c:
      bVar2 = true;
      if (QVar11 != (QWSPC101KeyboardHandler)0x0) goto LAB_00217708;
LAB_00217954:
      if (bVar2) {
        uVar9 = (uint)*(ushort *)((int)piVar4 + 6);
      }
      else {
        uVar9 = (uint)*(ushort *)(piVar4 + 1);
      }
    }
    goto LAB_0021770c;
  }
LAB_002176b4:
  if (iVar10 != 0x1023) {
    if (iVar10 == 0x1021) {
      this[0x27] = (QWSPC101KeyboardHandler)(bVar14 ^ 1);
    }
    else if (iVar10 == 0x1020) {
      this[0x25] = (QWSPC101KeyboardHandler)(bVar14 ^ 1);
    }
    else if ((iVar10 == 0x1024) && (bVar14 != 0)) {
      this[0x28] = (QWSPC101KeyboardHandler)((byte)this[0x28] ^ 1);
      (*(code *)puVar3)(0,0x4b31,&local_30);
      local_30 = local_30 & 0xfb;
      if (this[0x28] != (QWSPC101KeyboardHandler)0x0) {
        local_30 = local_30 | 4;
      }
      (*(code *)PTR_ioctl_0054a324)(0,0x4b32,(int)(char)local_30);
    }
    goto LAB_002176d4;
  }
  this[0x26] = (QWSPC101KeyboardHandler)(bVar14 ^ 1);
  if (piVar4 != (int *)0x0) goto LAB_002176dc;
LAB_00217984:
  if (iVar10 == 0xffff) goto LAB_00217814;
  QVar13 = this[0x26];
  QVar11 = this[0x27];
  QVar12 = this[0x25];
  if (*(int *)(this + 0x2c) == 1) {
    uVar9 = 0x2f;
    if (iVar10 != 0x2f) {
      if (iVar10 != 0x1005) goto LAB_002179a4;
      uVar9 = 0xd;
    }
  }
  else {
LAB_002179a4:
    uVar9 = 0xffff;
  }
LAB_0021770c:
  *(undefined4 *)(this + 0x30) = 0;
  if (QVar13 != (QWSPC101KeyboardHandler)0x0) {
    *(undefined4 *)(this + 0x30) = 0x20;
  }
  if (QVar11 == (QWSPC101KeyboardHandler)0x0) {
    uVar8 = *(uint *)(this + 0x30);
  }
  else {
    uVar8 = *(uint *)(this + 0x30) | 0x10;
    *(uint *)(this + 0x30) = uVar8;
  }
  if (QVar12 != (QWSPC101KeyboardHandler)0x0) {
    uVar8 = uVar8 | 8;
    *(uint *)(this + 0x30) = uVar8;
  }
  if (bVar5) {
    uVar8 = uVar8 | 0x4000;
    *(uint *)(this + 0x30) = uVar8;
  }
  if ((uVar9 != *(uint *)(this + 0x34)) || (bVar5 = bVar14 == 0, *(int *)(this + 0x38) != iVar10)) {
    bVar5 = false;
  }
  if ((this[0x24] != (QWSPC101KeyboardHandler)0x0) && (this[0x25] != (QWSPC101KeyboardHandler)0x0))
  {
    if (iVar10 == 0x4e) {
      iVar10 = 0x3b;
      uVar9 = 0x3b;
    }
    else if (iVar10 < 0x4f) {
      if (iVar10 == 0x47) {
        iVar10 = 0x2c;
        uVar9 = 0x2c;
      }
      else if (iVar10 < 0x48) {
        if (iVar10 == 0x43) {
          iVar10 = 0x2f;
          uVar9 = 0x2f;
        }
        else if (iVar10 < 0x44) {
          if (iVar10 == 0x41) {
            iVar10 = 0x21;
            uVar9 = 0x21;
          }
          else if (iVar10 == 0x42) {
            iVar10 = 0x3a;
            uVar9 = 0x3a;
          }
        }
        else if (iVar10 == 0x45) {
          iVar10 = 0x33;
          uVar9 = 0x33;
        }
        else if (iVar10 < 0x46) {
          iVar10 = 0x23;
          uVar9 = 0x23;
        }
        else {
          iVar10 = 0x25;
          uVar9 = 0x25;
        }
      }
      else if (iVar10 == 0x4a) {
        iVar10 = 0x2a;
        uVar9 = 0x2a;
      }
      else if (iVar10 < 0x4b) {
        if (iVar10 == 0x48) {
          iVar10 = 0x2e;
          uVar9 = 0x2e;
        }
        else if (iVar10 == 0x49) {
          iVar10 = 0x38;
          uVar9 = 0x38;
        }
      }
      else if (iVar10 == 0x4c) {
        iVar10 = 0x29;
        uVar9 = 0x29;
      }
      else if (iVar10 < 0x4d) {
        iVar10 = 0x28;
        uVar9 = 0x28;
      }
      else {
        iVar10 = 0x5c;
        uVar9 = 0x5c;
      }
    }
    else if (iVar10 == 0x55) {
      iVar10 = 0x37;
      uVar9 = 0x37;
    }
    else if (iVar10 < 0x56) {
      if (iVar10 == 0x51) {
        iVar10 = 0x31;
        uVar9 = 0x31;
      }
      else if (iVar10 < 0x52) {
        if (iVar10 == 0x4f) {
          iVar10 = 0x39;
          uVar9 = 0x39;
        }
        else if (iVar10 == 0x50) {
          iVar10 = 0x30;
          uVar9 = 0x30;
        }
      }
      else if (iVar10 == 0x53) {
        iVar10 = 0x40;
        uVar9 = 0x40;
      }
      else if (iVar10 < 0x54) {
        iVar10 = 0x34;
        uVar9 = 0x34;
      }
      else {
        iVar10 = 0x35;
        uVar9 = 0x35;
      }
    }
    else if (iVar10 == 0x59) {
      iVar10 = 0x36;
      uVar9 = 0x36;
    }
    else if (iVar10 < 0x5a) {
      if (iVar10 == 0x57) {
        iVar10 = 0x32;
        uVar9 = 0x32;
      }
      else if (iVar10 < 0x58) {
        iVar10 = 0x3f;
        uVar9 = 0x3f;
      }
      else {
        iVar10 = 0x3e;
        uVar9 = 0x3e;
      }
    }
    else if (iVar10 == 0x1003) {
      iVar10 = 0x1033;
      uVar9 = 0xffff;
    }
    else if (iVar10 == 0x1024) {
      iVar10 = 0x1032;
      uVar9 = 0xffff;
    }
    else if (iVar10 == 0x5a) {
      iVar10 = 0x3c;
      uVar9 = 0x3c;
    }
  }
  (**(code **)(*(int *)this + 0x3c))(this,uVar9,iVar10,uVar8,bVar14 ^ 1,bVar5);
  if (bVar14 == 0) {
    *(uint *)(this + 0x34) = uVar9;
    *(int *)(this + 0x38) = iVar10;
  }
  else {
    *(undefined4 *)(this + 0x34) = 0;
    *(undefined4 *)(this + 0x38) = 0;
  }
LAB_00217814:
  *(undefined4 *)(this + 0x2c) = 0;
  return;
}


/* ==== QWSUsbKeyboardHandler::readKeyboardData @ 00217f14 ==== */

/* QWSUsbKeyboardHandler::readKeyboardData() */

void __thiscall QWSUsbKeyboardHandler::readKeyboardData(QWSUsbKeyboardHandler *this)

{
  int iVar1;
  undefined1 auStack_18 [8];
  undefined4 local_10;
  int local_c;
  
  iVar1 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(this + 0x3c),auStack_18,0x10);
  if ((((iVar1 == 0x10) && (local_10 != 0x10011)) && (local_10 != 0x40004)) && (local_10 != 0)) {
    if (local_10._2_2_ == 0x1c) {
      local_10._2_2_ = 0x60;
LAB_00217fbc:
      if (local_c == 0) {
        local_10._2_2_ = local_10._2_2_ | 0x80;
      }
      (*(code *)PTR_doKey_0054e0b0)(this,local_10._2_2_ & 0xff);
      return;
    }
    if (local_10._2_2_ == 0x67) {
      (**(code **)(*(int *)this + 0x3c))(this,0,0x1013,0,local_c != 0,0);
    }
    else if (local_10._2_2_ == 0x6a) {
      (**(code **)(*(int *)this + 0x3c))(this,0,0x1014,0,local_c != 0,0);
    }
    else if (local_10._2_2_ == 0x6c) {
      (**(code **)(*(int *)this + 0x3c))(this,0,0x1015,0,local_c != 0,0);
    }
    else {
      if (local_10._2_2_ != 0x69) goto LAB_00217fbc;
      (**(code **)(*(int *)this + 0x3c))(this,0,0x1012,0,local_c != 0,0);
    }
  }
  return;
}


/* ==== QWSTtyKeyboardHandler::readKeyboardData @ 002180d8 ==== */

/* QWSTtyKeyboardHandler::readKeyboardData() */

void __thiscall QWSTtyKeyboardHandler::readKeyboardData(QWSTtyKeyboardHandler *this)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined1 local_70 [88];
  
  iVar1 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),local_70,0x50);
  if (0 < iVar1) {
    iVar3 = 0;
    puVar2 = local_70;
    do {
      iVar3 = iVar3 + 1;
      (*(code *)PTR_doKey_0054e0b0)(this,*puVar2);
      puVar2 = local_70 + iVar3;
    } while (iVar1 != iVar3);
  }
  return;
}


/* ==== QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler @ 0021831c ==== */

/* QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler() */

void __thiscall QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler(QWSVr41xxButtonsHandler *this)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  puVar1 = PTR_makeSharedNull_0054e1b0;
  piVar3 = *(int **)PTR_shared_null_0054e894;
  *(undefined **)this = PTR_vtable_0054aec4 + 8;
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)(*(code *)puVar1)();
    iVar2 = *piVar3;
    *(int **)(this + 0x24) = piVar3;
    *piVar3 = iVar2 + 1;
    return;
  }
  iVar2 = *piVar3;
  *(int **)(this + 0x24) = piVar3;
  *piVar3 = iVar2 + 1;
  return;
}


/* ==== QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler @ 002183c0 ==== */

/* QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler() */

void __thiscall QWSVr41xxButtonsHandler::QWSVr41xxButtonsHandler(QWSVr41xxButtonsHandler *this)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  puVar1 = PTR_makeSharedNull_0054e1b0;
  piVar3 = *(int **)PTR_shared_null_0054e894;
  *(undefined **)this = PTR_vtable_0054aec4 + 8;
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)(*(code *)puVar1)();
    iVar2 = *piVar3;
    *(int **)(this + 0x24) = piVar3;
    *piVar3 = iVar2 + 1;
    return;
  }
  iVar2 = *piVar3;
  *(int **)(this + 0x24) = piVar3;
  *piVar3 = iVar2 + 1;
  return;
}


/* ==== QWSyopyButtonsHandler::QWSyopyButtonsHandler @ 00218464 ==== */

/* QWSyopyButtonsHandler::QWSyopyButtonsHandler() */

void __thiscall QWSyopyButtonsHandler::QWSyopyButtonsHandler(QWSyopyButtonsHandler *this)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  puVar1 = PTR_makeSharedNull_0054e1b0;
  piVar3 = *(int **)PTR_shared_null_0054e894;
  *(undefined **)this = PTR_vtable_00550548 + 8;
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)(*(code *)puVar1)();
    iVar2 = *piVar3;
    *(int **)(this + 0x24) = piVar3;
    *piVar3 = iVar2 + 1;
    return;
  }
  iVar2 = *piVar3;
  *(int **)(this + 0x24) = piVar3;
  *piVar3 = iVar2 + 1;
  return;
}


/* ==== QWSVFbKeyboardHandler::initMetaObject @ 00218508 ==== */

/* QWSVFbKeyboardHandler::initMetaObject() */

void QWSVFbKeyboardHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00550de4 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054f178)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x23b0), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1b64,puVar1 + 0x23b0);
  }
                    /* WARNING: Could not recover jumptable at 0x00218594. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00548d90)();
  return;
}


/* ==== QWSVr41xxButtonsHandler::initMetaObject @ 002185b8 ==== */

/* QWSVr41xxButtonsHandler::initMetaObject() */

void QWSVr41xxButtonsHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054a1f0 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054f178)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x23b0), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1b4c,puVar1 + 0x23b0);
  }
                    /* WARNING: Could not recover jumptable at 0x00218644. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00548ab0)();
  return;
}


/* ==== QWSUsbKeyboardHandler::initMetaObject @ 00218668 ==== */

/* QWSUsbKeyboardHandler::initMetaObject() */

void QWSUsbKeyboardHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_UINT_005486a0;
  if (*(int *)PTR_metaObj_0054bddc != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054b1fc)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x1aec), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1b34,puVar1 + 0x1aec);
  }
                    /* WARNING: Could not recover jumptable at 0x002186f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_0054b614)();
  return;
}


/* ==== QWSSamsungKeypadHandler::initMetaObject @ 00218718 ==== */

/* QWSSamsungKeypadHandler::initMetaObject() */

void QWSSamsungKeypadHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_UINT_005486a0;
  if (*(int *)PTR_metaObj_0054b2f4 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054b1fc)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x1aec), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1b1c,puVar1 + 0x1aec);
  }
                    /* WARNING: Could not recover jumptable at 0x002187a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00550720)();
  return;
}


/* ==== QWSTtyKeyboardHandler::initMetaObject @ 002187c8 ==== */

/* QWSTtyKeyboardHandler::initMetaObject() */

void QWSTtyKeyboardHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_UINT_005486a0;
  if (*(int *)PTR_metaObj_0054e788 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054b1fc)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x1aec), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1b04,puVar1 + 0x1aec);
  }
                    /* WARNING: Could not recover jumptable at 0x00218854. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_005500bc)();
  return;
}


/* ==== QWSPC101KeyboardHandler::initMetaObject @ 00218878 ==== */

/* QWSPC101KeyboardHandler::initMetaObject() */

void QWSPC101KeyboardHandler::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_0054c954 != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_0054f178)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x23b0), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_UINT_005486a0 + 0x1aec,puVar1 + 0x23b0);
  }
                    /* WARNING: Could not recover jumptable at 0x00218904. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00548c34)();
  return;
}


/* ==== QWSyopyButtonsHandler::~QWSyopyButtonsHandler @ 002189d8 ==== */

/* QWSyopyButtonsHandler::~QWSyopyButtonsHandler() */

void __thiscall QWSyopyButtonsHandler::~QWSyopyButtonsHandler(QWSyopyButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_00550548 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x00218a54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSyopyButtonsHandler::~QWSyopyButtonsHandler @ 00218a64 ==== */

/* QWSyopyButtonsHandler::~QWSyopyButtonsHandler() */

void __thiscall QWSyopyButtonsHandler::~QWSyopyButtonsHandler(QWSyopyButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_00550548 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
                    /* WARNING: Could not recover jumptable at 0x00218af4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSyopyButtonsHandler::~QWSyopyButtonsHandler @ 00218b04 ==== */

/* QWSyopyButtonsHandler::~QWSyopyButtonsHandler() */

void __thiscall QWSyopyButtonsHandler::~QWSyopyButtonsHandler(QWSyopyButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_00550548 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x00218b80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler @ 00218b90 ==== */

/* QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler() */

void __thiscall QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = PTR_close_00550684;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054caf8 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar1)(iVar3);
  }
  if (*(int *)(this + 0x34) != 0) {
    (*(code *)PTR_operator_delete___0054be4c)(*(int *)(this + 0x34));
  }
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
                    /* WARNING: Could not recover jumptable at 0x00218c5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler @ 00218c6c ==== */

/* QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler() */

void __thiscall QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = PTR_close_00550684;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054caf8 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar1)(iVar3);
  }
  if (*(int *)(this + 0x34) != 0) {
    (*(code *)PTR_operator_delete___0054be4c)(*(int *)(this + 0x34));
  }
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x00218d24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler @ 00218d34 ==== */

/* QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler() */

void __thiscall QWSVFbKeyboardHandler::~QWSVFbKeyboardHandler(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = PTR_close_00550684;
  iVar3 = *(int *)(PTR_PTR_0054867c + -0x7c70);
  *(undefined **)this = PTR_vtable_0054caf8 + 8;
  if (-1 < iVar3) {
    (*(code *)puVar1)(iVar3);
  }
  if (*(int *)(this + 0x34) != 0) {
    (*(code *)PTR_operator_delete___0054be4c)(*(int *)(this + 0x34));
  }
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x00218dec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSVFbKeyboardHandler::QWSVFbKeyboardHandler @ 00218dfc ==== */

/* QWSVFbKeyboardHandler::QWSVFbKeyboardHandler() */

void __thiscall QWSVFbKeyboardHandler::QWSVFbKeyboardHandler(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  int *piVar9;
  QWSVFbKeyboardHandler *pQVar10;
  undefined1 auStack_38 [4];
  int *local_34;
  int *local_30;
  undefined *local_2c;
  int local_28;
  
  puVar3 = PTR_shared_null_0054e894;
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  piVar9 = *(int **)puVar3;
  pQVar10 = this + 0x24;
  *(undefined **)this = PTR_vtable_0054caf8 + 8;
  if (piVar9 == (int *)0x0) {
    piVar9 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar2 = PTR_operator_new___00551d64;
  puVar1 = PTR_PTR_0054867c;
  *piVar9 = *piVar9 + 1;
  *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  *(int **)(this + 0x24) = piVar9;
  *(undefined4 *)(this + 0x30) = 0x3c;
  *(undefined4 *)(this + 0x2c) = 0;
  uVar5 = (*(code *)puVar2)(0x3c);
  puVar4 = PTR_QString_0054a6ec;
  puVar2 = PTR_UINT_005486a0;
  *(undefined4 *)(this + 0x34) = uVar5;
  (*(code *)puVar4)(&local_34,puVar2 + 0x1c58);
  (*(code *)PTR_arg_0054fc00)(&local_30,&local_34,*(undefined4 *)PTR_qws_display_id_005493f8,0,10);
  (*(code *)PTR_operator__0054cdd4)(pQVar10,&local_30);
  iVar6 = *local_30;
  *local_30 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_30 == *(int **)puVar3) {
      *(undefined4 *)puVar3 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  iVar6 = *local_34;
  *local_34 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_34 == *(int **)puVar3) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_local8Bit_00552084)(&local_2c,pQVar10);
  iVar6 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_28 + 4),0x82);
  puVar3 = PTR__QGArray_0054a964;
  local_2c = PTR_vtable_0054946c + 8;
  *(int *)(puVar1 + -0x7c70) = iVar6;
  (*(code *)puVar3)(&local_2c);
  if (iVar6 < 0) {
    uVar5 = (*(code *)PTR_latin1_0054f874)(pQVar10);
    puVar7 = (undefined4 *)(*(code *)PTR___errno_location_0054f30c)();
    uVar8 = (*(code *)PTR_strerror_0054fa88)(*puVar7);
    (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1c70,uVar5,uVar8);
  }
  else {
    do {
      iVar6 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(puVar1 + -0x7c70),auStack_38,1);
    } while (0 < iVar6);
    uVar5 = (*(code *)PTR_operator_new_00549ef4)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)
              (uVar5,*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),0,this,0);
    puVar1 = PTR_connect_00550130;
    puVar3 = PTR_UINT_005486a0;
    *(undefined4 *)(this + 0x38) = uVar5;
    (*(code *)puVar1)(uVar5,puVar3 + 0x1bc8,this,puVar3 + 0x1bd8);
  }
  return;
}


/* ==== QWSServer::newKeyboardHandler @ 00219110 ==== */

/* QWSServer::newKeyboardHandler(QString const&) */

undefined4 __thiscall QWSServer::newKeyboardHandler(QWSServer *this,QString *param_1)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 local_30;
  undefined1 local_2f;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20 [2];
  
  puVar1 = PTR_shared_null_0054e894;
  local_20[0] = *(int **)PTR_shared_null_0054e894;
  if (local_20[0] == (int *)0x0) {
    local_24 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
    local_20[0] = *(int **)puVar1;
    *local_24 = *local_24 + 1;
    if (local_20[0] == (int *)0x0) {
      local_20[0] = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
      iVar2 = *local_20[0] + 1;
    }
    else {
      iVar2 = *local_20[0] + 1;
    }
  }
  else {
    iVar2 = *local_20[0];
    *local_20[0] = iVar2 + 1;
    iVar2 = iVar2 + 2;
    local_24 = local_20[0];
  }
  *local_20[0] = iVar2;
  local_2f = 0x3a;
  local_30 = 0;
  iVar2 = (*(code *)PTR_find_0054f4c4)(param_1,&local_30,0,1);
  if (iVar2 < 0) {
    (*(code *)PTR_operator__0054cdd4)(local_20,param_1);
  }
  else {
    (*(code *)PTR_left_0054d518)(&local_28,param_1,iVar2);
    (*(code *)PTR_operator__0054cdd4)(local_20,&local_28);
    iVar3 = *local_28;
    *local_28 = iVar3 + -1;
    if (iVar3 + -1 == 0) {
      if (local_28 == *(int **)puVar1) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
    }
    (*(code *)PTR_mid_0054eb40)(&local_2c,param_1,iVar2 + 1,0xffffffff);
    (*(code *)PTR_operator__0054cdd4)(&local_24,&local_2c);
    iVar2 = *local_2c;
    *local_2c = iVar2 + -1;
    if (iVar2 + -1 == 0) {
      if (local_2c == *(int **)puVar1) {
        *(undefined4 *)PTR_shared_null_0054e894 = 0;
      }
      (*(code *)PTR_deleteSelf_0054db6c)();
      iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x1c84);
      goto joined_r0x00219444;
    }
  }
  iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x1c84);
joined_r0x00219444:
  if (iVar2 == 0) {
    iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x1704);
    if (iVar2 == 0) {
      iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x1d00);
      if (iVar2 == 0) {
        iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x19f0);
        if (iVar2 == 0) {
          iVar2 = (*(code *)PTR_operator___00548a6c)(local_20,PTR_UINT_005486a0 + 0x1d6c);
          if (iVar2 == 0) {
            (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1dac);
            uVar4 = 0;
            uVar5 = (*(code *)PTR_latin1_0054f874)(param_1);
            uVar6 = (*(code *)PTR_latin1_0054f874)(&local_24);
            (*(code *)PTR_qWarning_0054a494)(PTR_UINT_005486a0 + 0x1de8,uVar5,uVar6);
          }
          else {
            (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1d74);
            uVar4 = (*(code *)PTR_operator_new_00549ef4)(0x3c);
            (*(code *)PTR_QWSSamsungKeypadHandler_0054a0c0)(uVar4,&local_24);
          }
        }
        else {
          (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1d38);
          uVar4 = (*(code *)PTR_operator_new_00549ef4)(0x44);
          (*(code *)PTR_QWSUsbKeyboardHandler_0054f6a4)(uVar4,&local_24,1);
        }
      }
      else {
        (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1d04);
        uVar4 = (*(code *)PTR_operator_new_00549ef4)(0x44);
        (*(code *)PTR_QWSUsbKeyboardHandler_0054f6a4)(uVar4,&local_24,0);
      }
    }
    else {
      (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1cc4);
      uVar4 = (*(code *)PTR_operator_new_00549ef4)(0x3c);
      (*(code *)PTR_QWSVFbKeyboardHandler_0054ccac)(uVar4);
    }
  }
  else {
    (*(code *)PTR_puts_0054ebd8)(PTR_UINT_005486a0 + 0x1c8c);
    uVar4 = 0;
  }
  iVar2 = *local_20[0];
  *local_20[0] = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_20[0] == *(int **)puVar1) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  iVar2 = *local_24;
  *local_24 = iVar2 + -1;
  if (iVar2 + -1 == 0) {
    if (local_24 == *(int **)puVar1) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  return uVar4;
}


/* ==== QWSVFbKeyboardHandler::QWSVFbKeyboardHandler @ 00219668 ==== */

/* QWSVFbKeyboardHandler::QWSVFbKeyboardHandler() */

void __thiscall QWSVFbKeyboardHandler::QWSVFbKeyboardHandler(QWSVFbKeyboardHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  int *piVar9;
  QWSVFbKeyboardHandler *pQVar10;
  undefined1 auStack_38 [4];
  int *local_34;
  int *local_30;
  undefined *local_2c;
  int local_28;
  
  puVar3 = PTR_shared_null_0054e894;
  (*(code *)PTR_QWSKeyboardHandler_0054db38)();
  piVar9 = *(int **)puVar3;
  pQVar10 = this + 0x24;
  *(undefined **)this = PTR_vtable_0054caf8 + 8;
  if (piVar9 == (int *)0x0) {
    piVar9 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar2 = PTR_operator_new___00551d64;
  puVar1 = PTR_PTR_0054867c;
  *piVar9 = *piVar9 + 1;
  *(undefined4 *)(puVar1 + -0x7c70) = 0xffffffff;
  *(int **)(this + 0x24) = piVar9;
  *(undefined4 *)(this + 0x30) = 0x3c;
  *(undefined4 *)(this + 0x2c) = 0;
  uVar5 = (*(code *)puVar2)(0x3c);
  puVar4 = PTR_QString_0054a6ec;
  puVar2 = PTR_UINT_005486a0;
  *(undefined4 *)(this + 0x34) = uVar5;
  (*(code *)puVar4)(&local_34,puVar2 + 0x1c58);
  (*(code *)PTR_arg_0054fc00)(&local_30,&local_34,*(undefined4 *)PTR_qws_display_id_005493f8,0,10);
  (*(code *)PTR_operator__0054cdd4)(pQVar10,&local_30);
  iVar6 = *local_30;
  *local_30 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_30 == *(int **)puVar3) {
      *(undefined4 *)puVar3 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  iVar6 = *local_34;
  *local_34 = iVar6 + -1;
  if (iVar6 + -1 == 0) {
    if (local_34 == *(int **)puVar3) {
      *(undefined4 *)PTR_shared_null_0054e894 = 0;
    }
    (*(code *)PTR_deleteSelf_0054db6c)();
  }
  (*(code *)PTR_local8Bit_00552084)(&local_2c,pQVar10);
  iVar6 = (*(code *)PTR_open_0054ad24)(*(undefined4 *)(local_28 + 4),0x82);
  puVar3 = PTR__QGArray_0054a964;
  local_2c = PTR_vtable_0054946c + 8;
  *(int *)(puVar1 + -0x7c70) = iVar6;
  (*(code *)puVar3)(&local_2c);
  if (iVar6 < 0) {
    uVar5 = (*(code *)PTR_latin1_0054f874)(pQVar10);
    puVar7 = (undefined4 *)(*(code *)PTR___errno_location_0054f30c)();
    uVar8 = (*(code *)PTR_strerror_0054fa88)(*puVar7);
    (*(code *)PTR_qDebug_00548b00)(PTR_UINT_005486a0 + 0x1c70,uVar5,uVar8);
  }
  else {
    do {
      iVar6 = (*(code *)PTR_read_00548bd0)(*(undefined4 *)(puVar1 + -0x7c70),auStack_38,1);
    } while (0 < iVar6);
    uVar5 = (*(code *)PTR_operator_new_00549ef4)(0x30);
    (*(code *)PTR_QSocketNotifier_0054a20c)
              (uVar5,*(undefined4 *)(PTR_PTR_0054867c + -0x7c70),0,this,0);
    puVar1 = PTR_connect_00550130;
    puVar3 = PTR_UINT_005486a0;
    *(undefined4 *)(this + 0x38) = uVar5;
    (*(code *)puVar1)(uVar5,puVar3 + 0x1bc8,this,puVar3 + 0x1bd8);
  }
  return;
}


/* ==== QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler @ 0021997c ==== */

/* QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler() */

void __thiscall QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler(QWSVr41xxButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_0054aec4 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
                    /* WARNING: Could not recover jumptable at 0x00219a0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler @ 00219a1c ==== */

/* QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler() */

void __thiscall QWSVr41xxButtonsHandler::~QWSVr41xxButtonsHandler(QWSVr41xxButtonsHandler *this)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  puVar2 = PTR_shared_null_0054e894;
  puVar1 = PTR_deleteSelf_0054db6c;
  piVar4 = *(int **)(this + 0x24);
  iVar3 = *piVar4;
  *(undefined **)this = PTR_vtable_0054aec4 + 8;
  *piVar4 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    if (piVar4 == *(int **)puVar2) {
      *(undefined4 *)puVar2 = 0;
    }
    (*(code *)puVar1)(piVar4);
  }
                    /* WARNING: Could not recover jumptable at 0x00219a98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR__QWSKeyboardHandler_0054bfbc)(this);
  return;
}


/* ==== QWSVFbKeyboardHandler::metaObject @ 00219b6c ==== */

/* QWSVFbKeyboardHandler::metaObject() const */

void QWSVFbKeyboardHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00548d90)();
  return;
}


/* ==== QWSVr41xxButtonsHandler::metaObject @ 00219b88 ==== */

/* QWSVr41xxButtonsHandler::metaObject() const */

void QWSVr41xxButtonsHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00548ab0)();
  return;
}


/* ==== QWSUsbKeyboardHandler::metaObject @ 00219ba4 ==== */

/* QWSUsbKeyboardHandler::metaObject() const */

void QWSUsbKeyboardHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_0054b614)();
  return;
}


/* ==== QWSSamsungKeypadHandler::metaObject @ 00219bc0 ==== */

/* QWSSamsungKeypadHandler::metaObject() const */

void QWSSamsungKeypadHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00550720)();
  return;
}


/* ==== QWSTtyKeyboardHandler::metaObject @ 00219bdc ==== */

/* QWSTtyKeyboardHandler::metaObject() const */

void QWSTtyKeyboardHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_005500bc)();
  return;
}


/* ==== QWSPC101KeyboardHandler::metaObject @ 00219bf8 ==== */

/* QWSPC101KeyboardHandler::metaObject() const */

void QWSPC101KeyboardHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00548c34)();
  return;
}


/* ==== QWSyopyButtonsHandler::metaObject @ 00219c14 ==== */

/* QWSyopyButtonsHandler::metaObject() const */

void QWSyopyButtonsHandler::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00548d94)();
  return;
}

