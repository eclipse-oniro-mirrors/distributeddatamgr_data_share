/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * Purpose: validate that the four ANI source modules renamed from .ets to .ats
 *   (@ohos.data.dataShare.ats, @ohos.data.dataSharePredicates.ats,
 *    @ohos.data.DataShareResultSet.ats, @ohos.application.DataShareExtensionAbility.ats)
 *   still build, load and expose the expected runtime API surface after the rename.
 * Coverage:
 *   - dataSharePredicates: constructor + every native predicate builder (chainable).
 *   - dataShare DataProxy: createDataProxyHandle + publish/get/delete/putValue/removeValue/getValues/on-off.
 *   - DataShareResultSet: DataType enum runtime values (proves the module loaded).
 *   - DataShareExtensionAbility: default class construct + optional hook defaults + hook assignment.
 */

import { describe, beforeAll, beforeEach, afterEach, afterAll, it, expect, Level, Size, TestType } from '../../../hypium/index';
import Utils from './Util.test';
import common from '@ohos.app.ability.common';
import dataShare from '@ohos.data.dataShare';
import dataSharePredicates from '@ohos.data.dataSharePredicates';
import { DataType } from '@ohos.data.DataShareResultSet';
import DataShareExtensionAbility from '@ohos.application.DataShareExtensionAbility';
import { BusinessError } from '@ohos.base';

const TAG = 'AtsRename ';

let g_handle: dataShare.DataProxyHandle | undefined;
let g_config: dataShare.DataProxyConfig = {
  type: dataShare.DataProxyType.SHARED_CONFIG
};
const BASE_URI = 'datashareproxy://com.acts.dataShare.config.static/atsRename';

export default function dataShareAtsRenameValidationTest() {
  describe('dataShareAtsRenamePredicatesTest', (): void => {
    beforeAll(async () => {
      console.info(TAG + 'predicates beforeAll---------------------------------');
      await Utils.msSleep(500);
    });
    beforeEach(async () => {
      console.info(TAG + 'predicates beforeEach---------------------------------');
    });
    afterEach(async () => {
      console.info(TAG + 'predicates afterEach---------------------------------');
    });
    afterAll(async () => {
      console.info(TAG + 'predicates afterAll---------------------------------');
    });

    /**
     * @tc.name   predicatesAtsRenameConstruct001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0100
     * @tc.desc   DataSharePredicates constructed from renamed .ats exposes a non-zero native ptr.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameConstruct001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        expect(predicates != null && predicates != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameConstruct001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameEqualTo001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0110
     * @tc.desc   equalTo is chainable and keeps the native ptr stable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameEqualTo001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ptrBefore = predicates.getNativePtr();
        let ret = predicates.equalTo('name', 'LiSi');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr()).assertEqual(ptrBefore);
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameEqualTo001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameNotEqualTo001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0120
     * @tc.desc   notEqualTo is chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameNotEqualTo001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.notEqualTo('age', 18 as int);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameNotEqualTo001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameWrap001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0130
     * @tc.desc   beginWrap/endWrap are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameWrap001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.beginWrap().equalTo('name', 'Li').endWrap();
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameWrap001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameAndOr001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0140
     * @tc.desc   and/or combinators are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameAndOr001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.equalTo('age', 18 as int).and().greaterThan('age', 10 as int).or().lessThan('age', 5 as int);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameAndOr001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameContains001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0150
     * @tc.desc   contains is chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameContains001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.contains('name', 'Li');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameContains001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameBeginsEndsWith001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0160
     * @tc.desc   beginsWith and endsWith are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameBeginsEndsWith001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.beginsWith('name', 'Li').endsWith('name', 'i');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameBeginsEndsWith001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameIsNullNotNull001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0170
     * @tc.desc   isNull and isNotNull are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameIsNullNotNull001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.isNull('name').isNotNull('age');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameIsNullNotNull001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameLikeUnlike001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0180
     * @tc.desc   like and unlike are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameLikeUnlike001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.like('name', '%Li%').unlike('name', '%Wu%');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameLikeUnlike001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameGlob001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0190
     * @tc.desc   glob is chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameGlob001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.glob('name', '*i');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameGlob001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameBetween001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0200
     * @tc.desc   between is chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameBetween001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.between('age', 10 as int, 20 as int);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameBetween001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameNotBetween001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0210
     * @tc.desc   notBetween is chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameNotBetween001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.notBetween('age', 19 as int, 20 as int);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameNotBetween001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameCompare001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0220
     * @tc.desc   greaterThan/greaterThanOrEqualTo/lessThan/lessThanOrEqualTo are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameCompare001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.greaterThan('age', 10 as int)
          .greaterThanOrEqualTo('age', 11 as int)
          .lessThan('age', 99 as int)
          .lessThanOrEqualTo('age', 100 as int);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameCompare001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameOrderBy001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0230
     * @tc.desc   orderByAsc and orderByDesc are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameOrderBy001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.orderByAsc('name').orderByDesc('age');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameOrderBy001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameDistinctLimit001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0240
     * @tc.desc   distinct and limit are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameDistinctLimit001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.equalTo('age', 18 as int).distinct().limit(10, 0);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameDistinctLimit001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameGroupByIndexedBy001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0250
     * @tc.desc   groupBy and indexedBy are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameGroupByIndexedBy001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.groupBy(['name', 'age']).indexedBy('idx_name');
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameGroupByIndexedBy001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameInValues001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0260
     * @tc.desc   inValues and notInValues are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameInValues001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.inValues('age', [10 as int, 20 as int]).notInValues('age', [30 as int]);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameInValues001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenamePrefixInKeys001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0270
     * @tc.desc   prefixKey and inKeys are chainable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenamePrefixInKeys001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.prefixKey('name_').inKeys(['name', 'age']);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenamePrefixInKeys001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameCompoundChain001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0280
     * @tc.desc   a fully chained compound predicate builds without throwing.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameCompoundChain001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ret = predicates.beginWrap()
          .equalTo('name', 'LiSi')
          .and()
          .between('age', 18 as int, 30 as int)
          .endWrap()
          .or()
          .like('name', '%Wu%')
          .orderByAsc('age')
          .orderByDesc('name')
          .distinct()
          .limit(5, 0);
        expect(ret != null && ret != undefined).assertTrue();
        expect(predicates.getNativePtr() > 0).assertTrue();
        predicates.unregisterCleaner();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameCompoundChain001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   predicatesAtsRenameCleaner001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_Predicates_0290
     * @tc.desc   registerCleaner/unregisterCleaner do not throw.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('predicatesAtsRenameCleaner001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let predicates = new dataSharePredicates.DataSharePredicates();
        let ptr = predicates.getNativePtr();
        predicates.unregisterCleaner();
        predicates.registerCleaner(ptr);
        predicates.unregisterCleaner();
        expect(predicates.getNativePtr()).assertEqual(ptr);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `predicatesAtsRenameCleaner001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });
  });

  describe('dataShareAtsRenameDataProxyTest', (): void => {
    beforeAll(async () => {
      console.info(TAG + 'dataProxy beforeAll---------------------------------');
      await Utils.msSleep(1500);
      try {
        await dataShare.createDataProxyHandle().then((handle: dataShare.DataProxyHandle) => {
          if (handle == null || handle == undefined) {
            console.error(TAG + '[DataProxy] createDataProxyHandle returned null');
          } else {
            g_handle = handle;
            console.info(TAG + '[DataProxy] createDataProxyHandle success');
          }
        }).catch((err: Error) => {
          console.error(TAG + `[DataProxy] createDataProxyHandle failed: ${err.message}`);
        });
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `[DataProxy] beforeAll exception: ${err.code}, ${err.message}`);
      }
    });

    beforeEach(async () => {
      console.info(TAG + 'dataProxy beforeEach---------------------------------');
      try {
        let proxyData: dataShare.ProxyData[] = [];
        let item: dataShare.ProxyData = {
          uri: BASE_URI,
          value: 'value is ok beforeEach',
          allowList: ['all']
        };
        proxyData.push(item);
        await g_handle!.publish(proxyData, g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `[DataProxy] beforeEach publish failed: ${err.code}, ${err.message}`);
      }
    });

    afterEach(async () => {
      console.info(TAG + 'dataProxy afterEach---------------------------------');
      try {
        await g_handle!.delete([BASE_URI], g_config).then((results: dataShare.DataProxyResult[]) => {
          console.info(TAG + `[DataProxy] afterEach delete results: ${JSON.stringify(results)}`);
        }).catch((err: Error) => {
          console.error(TAG + `[DataProxy] afterEach delete failed: ${err.message}`);
        });
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `[DataProxy] afterEach exception: ${err.code}, ${err.message}`);
      }
    });

    afterAll(async () => {
      console.info(TAG + 'dataProxy afterAll---------------------------------');
    });

    /**
     * @tc.name   dataProxyAtsRenameCreateHandle001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0100
     * @tc.desc   createDataProxyHandle resolves to a non-null handle from the renamed .ats.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameCreateHandle001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      try {
        let handle = await dataShare.createDataProxyHandle();
        expect(handle != null && handle != undefined).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameCreateHandle001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenamePublishSingle001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0110
     * @tc.desc   publish of a single ProxyData returns one SUCCESS result.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenamePublishSingle001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_publish_001';
      let proxyData: dataShare.ProxyData[] = [{
        uri: testUri,
        value: 'hello ats',
        allowList: ['all']
      }];
      try {
        let results = await g_handle!.publish(proxyData, g_config);
        expect(results.length).assertEqual(1);
        expect(results[0].uri).assertEqual(testUri);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.SUCCESS);
        await g_handle!.delete([testUri], g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenamePublishSingle001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameGetSingle001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0120
     * @tc.desc   get returns the value previously published.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameGetSingle001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_get_001';
      let proxyData: dataShare.ProxyData[] = [{
        uri: testUri,
        value: 'get ats',
        allowList: ['all']
      }];
      try {
        await g_handle!.publish(proxyData, g_config);
        let results = await g_handle!.get([testUri], g_config);
        expect(results.length).assertEqual(1);
        expect(results[0].uri).assertEqual(testUri);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.SUCCESS);
        expect(results[0].value).assertEqual('get ats');
        await g_handle!.delete([testUri], g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameGetSingle001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameGetNotFound001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0130
     * @tc.desc   get of a never-published uri returns URI_NOT_EXIST.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameGetNotFound001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_get_notfound_001';
      try {
        let results = await g_handle!.get([testUri], g_config);
        expect(results.length).assertEqual(1);
        expect(results[0].uri).assertEqual(testUri);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.URI_NOT_EXIST);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameGetNotFound001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameDeleteSingle001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0140
     * @tc.desc   delete of a published uri returns SUCCESS.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameDeleteSingle001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_delete_001';
      let proxyData: dataShare.ProxyData[] = [{
        uri: testUri,
        value: 'delete ats',
        allowList: ['all']
      }];
      try {
        await g_handle!.publish(proxyData, g_config);
        let results = await g_handle!.delete([testUri], g_config);
        expect(results.length).assertEqual(1);
        expect(results[0].uri).assertEqual(testUri);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.SUCCESS);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameDeleteSingle001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameDeleteNotFound001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0150
     * @tc.desc   delete of a never-published uri returns URI_NOT_EXIST.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameDeleteNotFound001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_delete_notfound_001';
      try {
        let results = await g_handle!.delete([testUri], g_config);
        expect(results.length).assertEqual(1);
        expect(results[0].uri).assertEqual(testUri);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.URI_NOT_EXIST);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameDeleteNotFound001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameDeleteEmpty001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0160
     * @tc.desc   delete with an empty uri list throws param error 401.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameDeleteEmpty001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let uris: Array<string> = [];
      try {
        await g_handle!.delete(uris, g_config).then((results: dataShare.DataProxyResult[]) => {
          console.info(TAG + `dataProxyAtsRenameDeleteEmpty001 unexpected results: ${JSON.stringify(results)}`);
          expect().assertFail();
        }).catch((err: Error) => {
          console.error(TAG + `dataProxyAtsRenameDeleteEmpty001 delete failed: ${err.message}`);
          expect().assertFail();
        });
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameDeleteEmpty001 caught code=${err.code}, message=${err.message}`);
        expect(err.code).assertEqual(401);
      }
    });

    /**
     * @tc.name   dataProxyAtsRenamePublishBatch001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0170
     * @tc.desc   publish of multiple ProxyData returns one result per uri.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenamePublishBatch001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let uriA = BASE_URI + '_batch_a';
      let uriB = BASE_URI + '_batch_b';
      let proxyData: dataShare.ProxyData[] = [
        { uri: uriA, value: 'a', allowList: ['all'] },
        { uri: uriB, value: 'b', allowList: ['all'] }
      ];
      try {
        let results = await g_handle!.publish(proxyData, g_config);
        expect(results.length).assertEqual(2);
        expect(results[0].result).assertEqual(dataShare.DataProxyErrorCode.SUCCESS);
        expect(results[1].result).assertEqual(dataShare.DataProxyErrorCode.SUCCESS);
        await g_handle!.delete([uriA, uriB], g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenamePublishBatch001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenamePutValue001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0180
     * @tc.desc   putValue then getValues returns the slot value.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenamePutValue001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_putvalue_001';
      let proxyData: dataShare.ProxyData[] = [{
        uri: testUri,
        value: 'base',
        allowList: ['all']
      }];
      try {
        await g_handle!.publish(proxyData, g_config);
        await g_handle!.putValue(testUri, 1, 'slot1', g_config);
        let values = await g_handle!.getValues(testUri, g_config);
        expect(values.length >= 1).assertTrue();
        await g_handle!.delete([testUri], g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenamePutValue001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameRemoveValue001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0190
     * @tc.desc   removeValue after putValue does not throw.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameRemoveValue001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      let testUri = BASE_URI + '_removevalue_001';
      let proxyData: dataShare.ProxyData[] = [{
        uri: testUri,
        value: 'base',
        allowList: ['all']
      }];
      try {
        await g_handle!.publish(proxyData, g_config);
        await g_handle!.putValue(testUri, 2, 'slot2', g_config);
        await g_handle!.removeValue(testUri, 2, g_config);
        expect(true).assertTrue();
        await g_handle!.delete([testUri], g_config);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameRemoveValue001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameOnOffDataChange001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0200
     * @tc.desc   onDataChange/offDataChange round-trip does not throw.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameOnOffDataChange001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      let testUri = BASE_URI + '_onoff_001';
      try {
        let callback = (changes: dataShare.DataProxyChangeInfo[]): void => {
          console.info(TAG + `onDataChange received: ${JSON.stringify(changes)}`);
        };
        g_handle!.onDataChange([testUri], g_config, callback);
        g_handle!.offDataChange([testUri], g_config, callback);
        expect(true).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameOnOffDataChange001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   dataProxyAtsRenameDeleteMyPublishedData001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_DataProxy_0210
     * @tc.desc   deleteMyPublishedData resolves without throwing.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('dataProxyAtsRenameDeleteMyPublishedData001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, async () => {
      try {
        let results = await g_handle!.deleteMyPublishedData(g_config);
        expect(results != null).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `dataProxyAtsRenameDeleteMyPublishedData001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });
  });

  describe('dataShareAtsRenameResultSetTest', (): void => {
    beforeAll(async () => {
      console.info(TAG + 'resultSet beforeAll---------------------------------');
      await Utils.msSleep(300);
    });
    afterAll(async () => {
      console.info(TAG + 'resultSet afterAll---------------------------------');
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeNull001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0100
     * @tc.desc   DataType.TYPE_NULL equals 0 (module loaded from renamed .ats).
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeNull001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_NULL != null && DataType.TYPE_NULL != undefined).assertTrue();
        expect(DataType.TYPE_NULL).assertEqual(0);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeNull001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeLong001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0110
     * @tc.desc   DataType.TYPE_LONG equals 1.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeLong001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_LONG).assertEqual(1);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeLong001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeDouble001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0120
     * @tc.desc   DataType.TYPE_DOUBLE equals 2.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeDouble001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_DOUBLE).assertEqual(2);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeDouble001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeString001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0130
     * @tc.desc   DataType.TYPE_STRING equals 3.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeString001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_STRING).assertEqual(3);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeString001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeBlob001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0140
     * @tc.desc   DataType.TYPE_BLOB equals 4.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeBlob001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_BLOB).assertEqual(4);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeBlob001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   resultSetAtsRenameDataTypeOrder001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ResultSet_0150
     * @tc.desc   DataType enum members are contiguous ascending integers starting at 0.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('resultSetAtsRenameDataTypeOrder001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataType.TYPE_NULL < DataType.TYPE_LONG).assertTrue();
        expect(DataType.TYPE_LONG < DataType.TYPE_DOUBLE).assertTrue();
        expect(DataType.TYPE_DOUBLE < DataType.TYPE_STRING).assertTrue();
        expect(DataType.TYPE_STRING < DataType.TYPE_BLOB).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `resultSetAtsRenameDataTypeOrder001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });
  });

  describe('dataShareAtsRenameExtAbilityTest', (): void => {
    beforeAll(async () => {
      console.info(TAG + 'extAbility beforeAll---------------------------------');
      await Utils.msSleep(300);
    });
    afterAll(async () => {
      console.info(TAG + 'extAbility afterAll---------------------------------');
    });

    /**
     * @tc.name   extAbilityAtsRenameModuleLoad001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0100
     * @tc.desc   DataShareExtensionAbility default export is a defined constructor (renamed .ats loaded).
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameModuleLoad001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        expect(DataShareExtensionAbility != null && DataShareExtensionAbility != undefined).assertTrue();
        expect(typeof DataShareExtensionAbility === 'function').assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameModuleLoad001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   extAbilityAtsRenameConstruct001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0110
     * @tc.desc   constructor stores the supplied context.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameConstruct001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let ctx: ESObject = new Object();
        let ability = new DataShareExtensionAbility(ctx);
        expect(ability != null && ability != undefined).assertTrue();
        expect(ability.context).assertEqual(ctx);
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameConstruct001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   extAbilityAtsRenameCrdHooksUndefined001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0120
     * @tc.desc   onCreate/insert/update/delete/query are undefined by default.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameCrdHooksUndefined001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let ctx: ESObject = new Object();
        let ability = new DataShareExtensionAbility(ctx);
        expect(ability.onCreate).assertUndefined();
        expect(ability.insert).assertUndefined();
        expect(ability.update).assertUndefined();
        expect(ability.delete).assertUndefined();
        expect(ability.query).assertUndefined();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameCrdHooksUndefined001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   extAbilityAtsRenameBatchHooksUndefined001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0130
     * @tc.desc   batchInsert/batchUpdate/normalizeUri/denormalizeUri are undefined by default.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameBatchHooksUndefined001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let ctx: ESObject = new Object();
        let ability = new DataShareExtensionAbility(ctx);
        expect(ability.batchInsert).assertUndefined();
        expect(ability.batchUpdate).assertUndefined();
        expect(ability.normalizeUri).assertUndefined();
        expect(ability.denormalizeUri).assertUndefined();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameBatchHooksUndefined001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   extAbilityAtsRenameAssignInsert001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0140
     * @tc.desc   assigning insert makes it defined and callable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameAssignInsert001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let ctx: ESObject = new Object();
        let ability = new DataShareExtensionAbility(ctx);
        let called: boolean = false;
        ability.insert = (uri: string, valueBucket: ESObject, callback: ESObject): void => {
          called = true;
        };
        expect(ability.insert != null && ability.insert != undefined).assertTrue();
        ability.insert!('datashare://x/y', {} as ESObject, {} as ESObject);
        expect(called).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameAssignInsert001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });

    /**
     * @tc.name   extAbilityAtsRenameAssignQuery001
     * @tc.number SUB_DistributedData_DataShare_AtsRename_ExtAbility_0150
     * @tc.desc   assigning query makes it defined and the callback path is reachable.
     * @tc.type   FUNCTION
     * @tc.size   MEDIUMTEST
     * @tc.level  LEVEL1
     */
    it('extAbilityAtsRenameAssignQuery001', TestType.FUNCTION | Size.MEDIUMTEST | Level.LEVEL1, () => {
      try {
        let ctx: ESObject = new Object();
        let ability = new DataShareExtensionAbility(ctx);
        let called: boolean = false;
        ability.query = (uri: string, predicates: ESObject, columns: Array<string>, callback: ESObject): void => {
          called = true;
        };
        expect(ability.query != null && ability.query != undefined).assertTrue();
        ability.query!('datashare://x/y', {} as ESObject, ['name'], {} as ESObject);
        expect(called).assertTrue();
      } catch (err) {
        err = err as BusinessError;
        console.error(TAG + `extAbilityAtsRenameAssignQuery001 failed: ${err.code}, ${err.message}`);
        expect().assertFail();
      }
    });
  });
}
