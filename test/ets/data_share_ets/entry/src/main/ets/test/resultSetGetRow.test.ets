/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { describe, beforeAll, it, expect } from '@ohos/hypium';
import dataShare from '@ohos.data.dataShare';
import dataSharePredicates from '@ohos.data.dataSharePredicates';
import { BusinessError } from '@ohos.base';
import common from '@ohos.app.ability.common';

export default function resultSetGetRowTest() {
  describe('resultSetGetRowTest', () => {
    const TAG = "[RESULTSET_GETROW_TEST]";
    const SILENT_URI = "datashareproxy://com.example.myapplication/entry/DB00/TBL00";
    const COL_NAME = "name";
    let context: common.UIAbilityContext;
    let helper: dataShare.DataShareHelper | undefined = undefined;

    beforeEach(async () => {
      context = AppStorage.get<common.UIAbilityContext>('TestAbilityContext') as common.UIAbilityContext;
      try {
        helper = await dataShare.createDataShareHelper(context, SILENT_URI, { isProxy: true });
      } catch (e) {
        await new Promise(resolve => setTimeout(resolve, 3000));
        helper = await dataShare.createDataShareHelper(context, SILENT_URI, { isProxy: true });
      }
      expect(helper != undefined).assertTrue();
    });

    async function insertRows(nameTag: string, count: number) {
      for (let i = 0; i < count; i++) {
        let vb: dataShare.ValuesBucket = { "name": nameTag, "age": i } as dataShare.ValuesBucket;
        let ret = await helper!.insert(SILENT_URI, vb);
        expect(ret > 0).assertTrue();
      }
    }

    async function deleteRows(nameTag: string) {
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      await helper!.delete(SILENT_URI, da);
    }

    it('ResultSetGetRow_0001', 0, async () => {
      const nameTag = "getrow_0001";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      expect(resultSet!.goToFirstRow()).assertTrue();
      let row = resultSet!.getRow();
      expect(row != undefined).assertTrue();
      expect(row[COL_NAME] == nameTag).assertTrue();
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRow_0002', 0, async () => {
      const nameTag = "getrow_0002";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.close();
      try {
        resultSet!.getRow();
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600001).assertTrue();
      }
      await deleteRows(nameTag);
    });

    it('ResultSetGetRow_0003', 0, async () => {
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, "getrow_nonexistent");
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      expect(resultSet!.rowCount == 0).assertTrue();
      try {
        resultSet!.getRow();
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600002).assertTrue();
      }
      resultSet!.close();
    });

    it('ResultSetGetRows_0001', 0, async () => {
      const nameTag = "getrows_0001";
      const rowCount = 3;
      await insertRows(nameTag, rowCount);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.goToFirstRow();
      let rows = await resultSet!.getRows(rowCount);
      expect(rows != undefined).assertTrue();
      expect(rows.length == rowCount).assertTrue();
      for (let i = 0; i < rowCount; i++) {
        expect(rows[i][COL_NAME] == nameTag).assertTrue();
        expect(rows[i]["age"] == i).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0002', 0, async () => {
      const nameTag = "getrows_0002";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.goToFirstRow();
      try {
        await resultSet!.getRows(0);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600003).assertTrue();
      }
      try {
        await resultSet!.getRows(-1);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600003).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0003', 0, async () => {
      const nameTag = "getrows_0003";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      expect(resultSet!.rowCount == 1).assertTrue();
      resultSet!.goToFirstRow();
      try {
        await resultSet!.getRows(2);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600002).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0004', 0, async () => {
      const nameTag = "getrows_0004";
      const totalRows = 4;
      await insertRows(nameTag, totalRows);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.goToFirstRow();
      const maxCount = 2;
      let rows = await resultSet!.getRows(maxCount);
      expect(rows != undefined).assertTrue();
      expect(rows.length == maxCount).assertTrue();
      for (let i = 0; i < maxCount; i++) {
        expect(rows[i][COL_NAME] == nameTag).assertTrue();
        expect(rows[i]["age"] == i).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0005', 0, async () => {
      const nameTag = "getrows_0005";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.close();
      try {
        await resultSet!.getRows(1);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600001).assertTrue();
      }
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0006', 0, async () => {
      const nameTag = "getrows_006";
      const totalRows = 4;
      await insertRows(nameTag, totalRows);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      const position = 2;
      const maxCount = 2;
      let rows = await resultSet!.getRows(maxCount, position);
      expect(rows != undefined).assertTrue();
      expect(rows.length == maxCount).assertTrue();
      for (let i = 0; i < maxCount; i++) {
        expect(rows[i][COL_NAME] == nameTag).assertTrue();
        expect(rows[i]["age"] == position + i).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0007', 0, async () => {
      const nameTag = "getrows_007";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.goToFirstRow();
      try {
        await resultSet!.getRows(1, -1);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600003).assertTrue();
      }
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0008', 0, async () => {
      const nameTag = "getrows_008";
      await insertRows(nameTag, 2);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.goToFirstRow();
      let rows = await resultSet!.getRows(2, undefined);
      expect(rows != undefined).assertTrue();
      expect(rows.length == 2).assertTrue();
      resultSet!.close();
      await deleteRows(nameTag);
    });

    it('ResultSetGetRows_0009', 0, async () => {
      const nameTag = "getrows_009";
      await insertRows(nameTag, 1);
      let da = new dataSharePredicates.DataSharePredicates();
      da.equalTo(COL_NAME, nameTag);
      let resultSet = await helper!.query(SILENT_URI, da, ["*"]);
      expect(resultSet != undefined).assertTrue();
      resultSet!.close();
      try {
        await resultSet!.getRows(1, -1);
        expect().assertFail();
      } catch (e) {
        expect((e as BusinessError).code == 15600001).assertTrue();
      }
      await deleteRows(nameTag);
    });
  });
}
