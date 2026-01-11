const path = require('path');
const addonPath = path.join(__dirname, 'build', 'Release', 'calc.node');
const addon = require(addonPath);

console.log('Result from calc:', addon.add(1, 2));
