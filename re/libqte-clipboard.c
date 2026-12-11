
/* ==== QClipboard::className @ 000ddd90 ==== */

/* QClipboard::className() const */

undefined * QClipboard::className(void)

{
  return PTR_LAB_0054868c + 0x2028;
}


/* ==== QClipboard::dataChanged @ 000debb0 ==== */

/* QClipboard::dataChanged() */

void __thiscall QClipboard::dataChanged(QClipboard *this)

{
                    /* WARNING: Could not recover jumptable at 0x000debc8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_activate_signal_0054ae18)(this,PTR_LAB_0054868c + 0x26a8);
  return;
}


/* ==== QClipboard::staticMetaObject @ 000e1ff0 ==== */

/* QClipboard::staticMetaObject() */

int QClipboard::staticMetaObject(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  puVar3 = PTR_metaObj_00550a9c;
  if (*(int *)PTR_metaObj_00550a9c == 0) {
    (*(code *)PTR_staticMetaObject_0054f9ac)();
    uVar7 = *(undefined4 *)(PTR_PTR_00548684 + -0xd90);
    uVar9 = *(undefined4 *)(PTR_PTR_00548684 + -0xd8c);
    puVar4 = (undefined4 *)(*(code *)PTR_new_metadata_0054f0c0)(1);
    puVar5 = (undefined4 *)(*(code *)PTR_new_metaaccess_0054df4c)(1);
    puVar1 = PTR_PTR_00548684;
    *puVar4 = PTR_LAB_0054868c + 0x2cec;
    puVar2 = PTR_new_metadata_0054f0c0;
    uVar10 = *(undefined4 *)(puVar1 + -0xd94);
    uVar8 = *(undefined4 *)(puVar1 + -0xd98);
    puVar4[2] = uVar9;
    puVar4[1] = uVar7;
    *puVar5 = 0;
    puVar6 = (undefined4 *)(*(code *)puVar2)(1);
    puVar1 = PTR_LAB_0054868c;
    *puVar6 = PTR_LAB_0054868c + 0x26a8;
    puVar6[2] = uVar10;
    puVar2 = PTR_LAB_0054868c;
    puVar6[1] = uVar8;
    uVar7 = (*(code *)PTR_new_metaobject_00551114)
                      (puVar2 + 0x2028,puVar1 + 0x26dc,puVar4,1,puVar6,1,0,0);
    puVar1 = PTR_set_slot_access_0054c74c;
    *(undefined4 *)puVar3 = uVar7;
    (*(code *)puVar1)(uVar7,puVar5);
    return *(int *)puVar3;
  }
  return *(int *)PTR_metaObj_00550a9c;
}


/* ==== QClipboard::tr @ 000f06fc ==== */

/* QClipboard::tr(char const*, char const*) */

char * QClipboard::tr(char *param_1,char *param_2)

{
  (*(code *)PTR_translate_0054a54c)
            (param_1,*(undefined4 *)PTR_qApp_0054b4d4,PTR_LAB_0054868c + 0x2028,param_2);
  return param_1;
}


/* ==== QClipboard::tr @ 000f0758 ==== */

/* QClipboard::tr(char const*) */

QClipboard * __thiscall QClipboard::tr(QClipboard *this,char *param_1)

{
  (*(code *)PTR_translate_0054a54c)
            (this,*(undefined4 *)PTR_qApp_0054b4d4,PTR_LAB_0054868c + 0x2028,param_1,0);
  return this;
}


/* ==== QClipboard::initMetaObject @ 000fdd74 ==== */

/* QClipboard::initMetaObject() */

void QClipboard::initMetaObject(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_LAB_0054868c;
  if (*(int *)PTR_metaObj_00550a9c != 0) {
    return;
  }
  iVar2 = (*(code *)PTR_className_00548b40)();
  if ((iVar2 == 0) || (iVar2 = (*(code *)PTR_strcmp_005507c0)(iVar2,puVar1 + 0x26dc), iVar2 != 0)) {
    (*(code *)PTR_badSuperclassWarning_0054bc94)(PTR_LAB_0054868c + 0x2028,puVar1 + 0x26dc);
  }
                    /* WARNING: Could not recover jumptable at 0x000fde00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_staticMetaObject_00549924)();
  return;
}


/* ==== QClipboard::metaObject @ 0010253c ==== */

/* QClipboard::metaObject() const */

void QClipboard::metaObject(void)

{
  (*(code *)PTR_staticMetaObject_00549924)();
  return;
}


/* ==== QClipboardData::~QClipboardData @ 001cccc4 ==== */

/* QClipboardData::~QClipboardData() */

void __thiscall QClipboardData::~QClipboardData(QClipboardData *this)

{
  QClipboardData *pQVar1;
  QClipboardData *pQVar2;
  QClipboardData *pQVar3;
  
  if (*(int **)this != (int *)0x0) {
    (**(code **)(**(int **)this + 4))();
  }
  pQVar2 = this + 0x14;
  pQVar3 = this + 0x24;
  while (pQVar1 = pQVar2, this + 4 != pQVar3) {
    (*(code *)**(undefined4 **)pQVar1)(pQVar1);
    pQVar2 = pQVar1 + -0x10;
    pQVar3 = pQVar1;
  }
  return;
}


/* ==== QClipboardData::~QClipboardData @ 001ccd4c ==== */

/* QClipboardData::~QClipboardData() */

void __thiscall QClipboardData::~QClipboardData(QClipboardData *this)

{
  QClipboardData *pQVar1;
  QClipboardData *pQVar2;
  QClipboardData *pQVar3;
  
  if (*(int **)this != (int *)0x0) {
    (**(code **)(**(int **)this + 4))();
  }
  pQVar2 = this + 0x14;
  pQVar3 = this + 0x24;
  while (pQVar1 = pQVar2, this + 4 != pQVar3) {
    (*(code *)**(undefined4 **)pQVar1)(pQVar1);
    pQVar2 = pQVar1 + -0x10;
    pQVar3 = pQVar1;
  }
  return;
}


/* ==== QClipboardData::clear @ 001ccdd4 ==== */

/* QClipboardData::clear() */

void __thiscall QClipboardData::clear(QClipboardData *this)

{
  int *piVar1;
  
  piVar1 = *(int **)this;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))(piVar1);
  }
  *(undefined4 *)this = 0;
  return;
}


/* ==== QClipboard::ownerDestroyed @ 001cce24 ==== */

/* QClipboard::ownerDestroyed() */

void QClipboard::ownerDestroyed(void)

{
  return;
}


/* ==== QClipboard::connectNotify @ 001cce2c ==== */

/* QClipboard::connectNotify(char const*) */

void QClipboard::connectNotify(char *param_1)

{
  return;
}


/* ==== cleanupClipboardData @ 001cce34 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* cleanupClipboardData() */

void cleanupClipboardData(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_PTR_0054867c;
  iVar2 = *(int *)(PTR_PTR_0054867c + 0x3ba0);
  if (iVar2 != 0) {
    (*(code *)PTR__QClipboardData_0054da40)(iVar2);
    (*(code *)PTR_operator_delete_0054f0c8)(iVar2);
  }
  *(undefined4 *)(puVar1 + 0x3ba0) = 0;
  return;
}


/* ==== QClipboard::event @ 001ccea8 ==== */

/* QClipboard::event(QEvent*) */

undefined4 __thiscall QClipboard::event(QClipboard *this,QEvent *param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 4) == 0x28) {
    uVar1 = 1;
    if (*(int *)(*(int *)(param_1 + 0xc) + 0x28) == 0) {
      (*(code *)PTR_dataChanged_0054b3f8)();
      return 1;
    }
  }
  else {
    uVar1 = (*(code *)PTR_event_0054bf78)();
  }
  return uVar1;
}


/* ==== QClipboard::text @ 001ccf2c ==== */

/* QClipboard::text() const */

QClipboard * __thiscall QClipboard::text(QClipboard *this)

{
  undefined *puVar1;
  undefined4 uVar2;
  int local_18;
  int local_14;
  
  puVar1 = PTR_PTR_0054867c;
  if (PTR_PTR_0054867c[0x3ba8] == '\0') {
    uVar2 = (*(code *)PTR_qwsDisplay_0054d6bc)();
    (*(code *)PTR_addProperty_0054f234)(uVar2,0,"QHBoxLayoutD1Ev");
    puVar1[0x3ba8] = 1;
  }
  uVar2 = (*(code *)PTR_qwsDisplay_0054d6bc)();
  (*(code *)PTR_getProperty_0054e7d8)(uVar2,0,"QHBoxLayoutD1Ev",&local_18,&local_14);
  (*(code *)PTR_QString_00551a3c)(this,local_18,local_14 / 2);
  if (local_18 != 0) {
    (*(code *)PTR_operator_delete___0054be4c)(local_18);
  }
  return this;
}


/* ==== QClipboard::text @ 001cd02c ==== */

/* QClipboard::text(QCString&) const */

QCString * QClipboard::text(QCString *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined *puVar4;
  int in_a2;
  int *piVar5;
  int *local_20 [2];
  
  puVar2 = PTR_shared_null_0054e894;
  piVar5 = *(int **)PTR_shared_null_0054e894;
  if (piVar5 == (int *)0x0) {
    piVar5 = (int *)(*(code *)PTR_makeSharedNull_0054e1b0)();
  }
  puVar1 = PTR_strcmp_005507c0;
  iVar3 = *(int *)(*(int *)(in_a2 + 4) + 4);
  puVar4 = PTR_UINT_005486a0 + 0x620;
  *piVar5 = *piVar5 + 1;
  *(int **)param_1 = piVar5;
  if (iVar3 != 0) {
    iVar3 = (*(code *)puVar1)(iVar3,puVar4);
    if (iVar3 == 0) {
      (*(code *)PTR_text_00550d18)(local_20);
      (*(code *)PTR_operator__0054cdd4)(param_1,local_20);
      puVar1 = PTR_deleteSelf_0054db6c;
      iVar3 = *local_20[0];
      *local_20[0] = iVar3 + -1;
      if (iVar3 + -1 == 0) {
        if (local_20[0] == *(int **)puVar2) {
          *(undefined4 *)puVar2 = 0;
        }
        (*(code *)puVar1)(local_20[0]);
      }
    }
  }
  return param_1;
}


/* ==== QClipboardData::QClipboardData @ 001cd158 ==== */

/* QClipboardData::QClipboardData() */

void __thiscall QClipboardData::QClipboardData(QClipboardData *this)

{
  QClipboardData *pQVar1;
  QClipboardData *pQVar2;
  
  pQVar1 = this + 4;
  do {
    pQVar2 = pQVar1 + 0x10;
    (*(code *)PTR_QPixmap_0054adc8)(pQVar1);
    pQVar1 = pQVar2;
  } while (pQVar2 != this + 0x24);
  *(undefined4 *)(this + 0x24) = 0;
  *(undefined4 *)this = 0;
  return;
}


/* ==== clipboardData @ 001cd1c4 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* clipboardData() */

int clipboardData(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  
  puVar1 = PTR_PTR_0054867c;
  if (*(int *)(PTR_PTR_0054867c + 0x3ba0) == 0) {
    iVar4 = (*(code *)PTR_operator_new_00549ef4)(0x28);
    (*(code *)PTR_QClipboardData_005511b0)(iVar4);
    puVar3 = PTR_qt_check_pointer_0054f5a4;
    puVar2 = PTR_UINT_005486a0;
    *(int *)(puVar1 + 0x3ba0) = iVar4;
    (*(code *)puVar3)(iVar4 == 0,puVar2 + 0x628,0xad);
    (*(code *)PTR_qAddPostRoutine_00549670)(PTR_LAB_005486dc + -0x31cc);
    return *(int *)(puVar1 + 0x3ba0);
  }
  return *(int *)(PTR_PTR_0054867c + 0x3ba0);
}


/* ==== QClipboard::setData @ 001cd288 ==== */

/* QClipboard::setData(QMimeSource*) */

void __thiscall QClipboard::setData(QClipboard *this,QMimeSource *param_1)

{
  undefined *puVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  
  puVar1 = PTR_PTR_0054867c;
  piVar2 = (int *)(*(code *)(PTR_LAB_005486dc + -0x2e3c))();
  if (*(int *)(puVar1 + 0x3ba4) == 0) {
    uVar4 = (*(code *)PTR_operator_new_00549ef4)(0x9c);
    (*(code *)PTR_QWidget_0054e3bc)(uVar4,0,PTR_UINT_005486a0 + 0x644,0);
    *(undefined4 *)(puVar1 + 0x3ba4) = uVar4;
    (*(code *)PTR_qAddPostRoutine_00549670)(PTR_LAB_005486dc + -0x33a0);
  }
  piVar3 = (int *)*piVar2;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))(piVar3);
  }
  *piVar2 = (int)param_1;
                    /* WARNING: Could not recover jumptable at 0x001cd334. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_dataChanged_0054b3f8)(this);
  return;
}


/* ==== QClipboard::data @ 001cd390 ==== */

/* QClipboard::data() const */

undefined4 QClipboard::data(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(*(code *)(PTR_LAB_005486dc + -0x2e3c))();
  return *puVar1;
}


/* ==== QClipboardData::QClipboardData @ 001cd3d4 ==== */

/* QClipboardData::QClipboardData() */

void __thiscall QClipboardData::QClipboardData(QClipboardData *this)

{
  QClipboardData *pQVar1;
  QClipboardData *pQVar2;
  
  pQVar1 = this + 4;
  do {
    pQVar2 = pQVar1 + 0x10;
    (*(code *)PTR_QPixmap_0054adc8)(pQVar1);
    pQVar1 = pQVar2;
  } while (pQVar2 != this + 0x24);
  *(undefined4 *)(this + 0x24) = 0;
  *(undefined4 *)this = 0;
  return;
}


/* ==== QClipboard::setText @ 001cd440 ==== */

/* QClipboard::setText(QString const&) */

void __thiscall QClipboard::setText(QClipboard *this,QString *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined *local_18 [2];
  
  puVar2 = PTR_PTR_0054867c;
  if (PTR_PTR_0054867c[0x3ba8] == '\0') {
    uVar1 = (*(code *)PTR_qwsDisplay_0054d6bc)();
    (*(code *)PTR_addProperty_0054f234)(uVar1,0,"QHBoxLayoutD1Ev");
    puVar2[0x3ba8] = 1;
  }
  (*(code *)PTR_QGArray_0054a59c)(local_18);
  puVar2 = PTR_vtable_0054946c + 8;
  local_18[0] = puVar2;
  (*(code *)PTR_duplicate_0054fdb8)
            (local_18,*(undefined4 *)(*(int *)param_1 + 4),*(int *)(*(int *)param_1 + 0xc) << 1);
  uVar1 = (*(code *)PTR_qwsDisplay_0054d6bc)();
  (*(code *)PTR_setProperty_0054a718)(uVar1,0,"QHBoxLayoutD1Ev",0,local_18);
  local_18[0] = puVar2;
  (*(code *)PTR__QGArray_0054a964)(local_18);
  return;
}


/* ==== QClipboard::clear @ 001cd55c ==== */

/* QClipboard::clear() */

void __thiscall QClipboard::clear(QClipboard *this)

{
                    /* WARNING: Could not recover jumptable at 0x001cd570. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_setText_00550988)(this,PTR_null_0054a4d0);
  return;
}


/* ==== QClipboard::setPixmap @ 002493f0 ==== */

/* QClipboard::setPixmap(QPixmap const&) */

void QClipboard::setPixmap(QPixmap *param_1)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_18 [8];
  
  (*(code *)PTR_convertToImage_00550ac0)(auStack_18);
  iVar1 = (*(code *)PTR_operator_new_00549ef4)(0x58);
  (*(code *)PTR_QImageDrag_0054a5ec)(iVar1,auStack_18,0,0);
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = iVar1 + 0x24;
  }
  (*(code *)PTR_setData_0054bf90)(param_1,iVar2);
  (*(code *)PTR__QImage_0054c62c)(auStack_18);
  return;
}


/* ==== QClipboard::pixmap @ 002494b4 ==== */

/* QClipboard::pixmap() const */

QClipboard * __thiscall QClipboard::pixmap(QClipboard *this)

{
  undefined4 uVar1;
  
  (*(code *)PTR_QPixmap_0054adc8)();
  uVar1 = (*(code *)PTR_data_005507a0)();
  (*(code *)PTR_decode_00551b08)(uVar1,this);
  return this;
}


/* ==== QClipboard::setImage @ 00249530 ==== */

/* QClipboard::setImage(QImage const&) */

void __thiscall QClipboard::setImage(QClipboard *this,QImage *param_1)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_18 [8];
  
  (*(code *)PTR_QImage_0055134c)(auStack_18);
  iVar1 = (*(code *)PTR_operator_new_00549ef4)(0x58);
  (*(code *)PTR_QImageDrag_0054a5ec)(iVar1,auStack_18,0,0);
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = iVar1 + 0x24;
  }
  (*(code *)PTR_setData_0054bf90)(this,iVar2);
  (*(code *)PTR__QImage_0054c62c)(auStack_18);
  return;
}


/* ==== QClipboard::image @ 002495f4 ==== */

/* QClipboard::image() const */

QClipboard * __thiscall QClipboard::image(QClipboard *this)

{
  undefined4 uVar1;
  
  (*(code *)PTR_QImage_0054aa40)();
  uVar1 = (*(code *)PTR_data_005507a0)();
  (*(code *)PTR_decode_0054fb7c)(uVar1,this);
  return this;
}


/* ==== QClipboard::~QClipboard @ 00249670 ==== */

/* QClipboard::~QClipboard() */

void __thiscall QClipboard::~QClipboard(QClipboard *this)

{
  undefined *puVar1;
  
  puVar1 = PTR__QObject_005504fc;
  *(undefined **)this = PTR_vtable_0054c05c + 8;
  (*(code *)puVar1)();
                    /* WARNING: Could not recover jumptable at 0x002496b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_operator_delete_0054f0c8)(this);
  return;
}


/* ==== QClipboard::~QClipboard @ 002496c0 ==== */

/* QClipboard::~QClipboard() */

void __thiscall QClipboard::~QClipboard(QClipboard *this)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = PTR__QObject_005504fc;
                    /* WARNING: Could not recover jumptable at 0x002496d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  *(undefined **)this = PTR_vtable_0054c05c + 8;
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


/* ==== QClipboard::~QClipboard @ 002496e0 ==== */

/* QClipboard::~QClipboard() */

void __thiscall QClipboard::~QClipboard(QClipboard *this)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = PTR__QObject_005504fc;
                    /* WARNING: Could not recover jumptable at 0x002496f8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  *(undefined **)this = PTR_vtable_0054c05c + 8;
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


/* ==== QClipboard::QClipboard @ 00249700 ==== */

/* QClipboard::QClipboard(QObject*, char const*) */

void __thiscall QClipboard::QClipboard(QClipboard *this,QObject *param_1,char *param_2)

{
  (*(code *)PTR_QObject_0054e910)();
  *(undefined **)this = PTR_vtable_0054c05c + 8;
  return;
}


/* ==== QClipboard::QClipboard @ 00249754 ==== */

/* QClipboard::QClipboard(QObject*, char const*) */

void __thiscall QClipboard::QClipboard(QClipboard *this,QObject *param_1,char *param_2)

{
  (*(code *)PTR_QObject_0054e910)();
  *(undefined **)this = PTR_vtable_0054c05c + 8;
  return;
}

