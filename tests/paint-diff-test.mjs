import assert from 'node:assert/strict'
import {paintDiff} from './paint-diff.mjs'

const diff=paintDiff()
const image={width:4,height:2,data:new Uint8ClampedArray(32)}
diff.update(image,0,0,4,2)
assert.equal(diff.sample(),-1)
image.data[4]=255
diff.update(image,1,0,1,1)
image.data[4]=0
diff.update(image,1,0,1,1)
assert.equal(diff.sample(),0)
image.data[0]=image.data[1]=image.data[31]=255
diff.update(image,0,0,1,1)
diff.update(image,3,1,1,1)
assert.equal(diff.sample(),2)
assert.equal(diff.sample(),0)
diff.update({...image,width:2,height:4},0,0,2,4)
assert.equal(diff.sample(),-1)
