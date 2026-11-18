#!/usr/bin/env node
const {input} = require('../common/common.js');

(async function main() {
    const line = await input('Enter number: ');
    const num = parseInt(line, 10);
    console.log('The number: ' + num);
})();
