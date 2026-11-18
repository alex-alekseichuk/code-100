#!/usr/bin/env node
const {input} = require('../common/common.js');

(async function main() {
    const line = await input('Enter several words: ');
    const words = line.split(' ');
    for (const w of words) {
        console.log(w);
    }
    const str = words.join(' ');
    console.log(str);
})();
