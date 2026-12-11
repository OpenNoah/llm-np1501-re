
/* ==== QMultiLineEdit::recalcIM @ 00385f5c ==== */

/* QMultiLineEdit::recalcIM() */

void __thiscall QMultiLineEdit::recalcIM(QMultiLineEdit *this)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  
  iVar6 = *(int *)(this + 0x108);
  uVar9 = *(undefined4 *)(iVar6 + 0x2b0);
  *(int *)(iVar6 + 0x2b4) = *(int *)(iVar6 + 0x2ac) + *(int *)(iVar6 + 0x2c0);
  *(undefined4 *)(iVar6 + 0x2b8) = uVar9;
  *(undefined4 *)(this + 0x118) = uVar9;
  iVar8 = *(int *)(iVar6 + 700);
  iVar2 = *(int *)(iVar6 + 0x2ac);
  *(undefined4 *)(this + 300) = 0;
  iVar2 = iVar2 + iVar8;
  *(int *)(this + 0x114) = iVar2;
  *(int *)(this + 0x11c) = iVar2;
  *(undefined4 *)(this + 0x120) = uVar9;
  iVar8 = *(int *)(iVar6 + 0x2c4);
  *(undefined4 *)(this + 0x128) = uVar9;
  *(int *)(this + 0x124) = iVar2 + iVar8;
  iVar2 = *(int *)(iVar6 + 0x2ac);
  iVar8 = *(int *)(iVar6 + 0x2b0);
  iVar11 = iVar2 + *(int *)(iVar6 + 0x2c0);
  iVar7 = iVar2 + *(int *)(iVar6 + 700);
  if (0 < iVar11) {
    iVar12 = iVar11;
    if (iVar7 < iVar11) {
      iVar6 = iVar7 + *(int *)(iVar6 + 0x2c4);
      if (iVar6 < iVar11) {
        iVar12 = iVar6;
      }
    }
    else {
      iVar6 = iVar11 + *(int *)(iVar6 + 0x2c4);
      iVar7 = iVar11;
      if (iVar6 < iVar11) {
        iVar12 = iVar6;
      }
    }
    piVar3 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(this + 0x104),iVar8);
    while ((piVar3 != (int *)0x0 && ((int *)*piVar3 != (int *)0x0))) {
      iVar6 = *(int *)(*(int *)*piVar3 + 0xc);
      if (iVar6 < iVar2) {
        iVar2 = iVar2 - iVar6;
      }
      else if (-1 < iVar2) {
        iVar5 = *(int *)(this + 0x108);
        *(int *)(iVar5 + 0x2ac) = iVar2;
        iVar2 = -1;
        *(int *)(iVar5 + 0x2b0) = iVar8;
      }
      if ((iVar6 < iVar7) || ((iVar7 == iVar6 && (iVar7 < iVar11)))) {
        iVar7 = iVar7 - iVar6;
        if (iVar6 < iVar12) goto LAB_0038609c;
LAB_00386198:
        if (-1 < iVar12) {
          *(int *)(this + 0x124) = iVar12;
          *(int *)(this + 0x128) = iVar8;
          iVar12 = -1;
        }
      }
      else {
        if (-1 < iVar7) {
          *(int *)(this + 0x11c) = iVar7;
          *(int *)(this + 0x114) = iVar7;
          *(int *)(this + 0x118) = iVar8;
          *(int *)(this + 0x120) = iVar8;
          iVar7 = -1;
        }
        if (iVar12 <= iVar6) goto LAB_00386198;
LAB_0038609c:
        iVar12 = iVar12 - iVar6;
      }
      if (iVar11 <= iVar6) {
        iVar2 = *(int *)(this + 0x108);
        *(int *)(iVar2 + 0x2b4) = iVar11;
        *(int *)(iVar2 + 0x2b8) = iVar8;
        return;
      }
      iVar11 = iVar11 - iVar6;
      iVar8 = iVar8 + 1;
      if (iVar11 < 1) {
        return;
      }
      piVar3 = (int *)(*(code *)PTR_locate_0054b508)(*(undefined4 *)(this + 0x104),iVar8);
    }
    if (iVar2 < 0) {
      iVar8 = *(int *)(this + 0x108);
      iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
      puVar1 = PTR_locate_0054b508;
      iVar6 = *(int *)(this + 0x108);
      uVar9 = *(undefined4 *)(this + 0x104);
      uVar10 = *(undefined4 *)(iVar6 + 0x2b0);
      *(int *)(iVar8 + 0x2b8) = iVar2 + -1;
      puVar4 = (undefined4 *)(*(code *)puVar1)(uVar9,uVar10);
      piVar3 = (int *)0x0;
      if (puVar4 != (undefined4 *)0x0) {
        piVar3 = (int *)*puVar4;
      }
      iVar8 = *(int *)(this + 0x108);
      iVar2 = *(int *)(iVar8 + 0x2c0);
      *(undefined4 *)(iVar6 + 0x2b4) = *(undefined4 *)(*piVar3 + 0xc);
      *(int *)(iVar8 + 0x2c0) = iVar2 - iVar11;
      if (-1 < iVar7) {
        uVar9 = *(undefined4 *)(iVar8 + 0x2b8);
        *(undefined4 *)(this + 0x118) = uVar9;
        uVar10 = *(undefined4 *)(iVar8 + 0x2b4);
        *(undefined4 *)(this + 0x120) = uVar9;
        *(undefined4 *)(this + 0x11c) = uVar10;
        *(undefined4 *)(this + 0x114) = uVar10;
        *(int *)(iVar8 + 700) = *(int *)(iVar8 + 700) - iVar7;
      }
      if (-1 < iVar12) {
        *(undefined4 *)(this + 0x128) = *(undefined4 *)(iVar8 + 0x2b8);
        *(undefined4 *)(this + 0x124) = *(undefined4 *)(iVar8 + 0x2b4);
        *(int *)(iVar8 + 0x2c4) = *(int *)(iVar8 + 0x2c4) - iVar12;
      }
    }
    else {
      iVar8 = *(int *)(this + 0x108);
      iVar2 = (**(code **)**(undefined4 **)(this + 0x104))();
      iVar11 = *(int *)(this + 0x108);
      *(int *)(iVar8 + 0x2b0) = iVar2 + -1;
      puVar4 = (undefined4 *)
               (*(code *)PTR_locate_0054b508)
                         (*(undefined4 *)(this + 0x104),*(undefined4 *)(iVar11 + 0x2b0));
      piVar3 = (int *)0x0;
      if (puVar4 != (undefined4 *)0x0) {
        piVar3 = (int *)*puVar4;
      }
      iVar2 = *(int *)(this + 0x108);
      uVar9 = *(undefined4 *)(iVar2 + 0x2b0);
      *(undefined4 *)(iVar11 + 0x2ac) = *(undefined4 *)(*piVar3 + 0xc);
      *(undefined4 *)(iVar2 + 0x2b8) = uVar9;
      *(undefined4 *)(iVar2 + 0x2b4) = *(undefined4 *)(iVar2 + 0x2ac);
      *(undefined4 *)(iVar2 + 0x2c0) = 0;
      *(undefined4 *)(iVar2 + 700) = 0;
      *(undefined4 *)(iVar2 + 0x2c4) = 0;
    }
  }
  return;
}

