#!/usr/bin/env node
// legion_dxt1.js <list>: "raw rgba file;size;target.blp" per line -> BLP2 DXT1 with a full mip chain. size = 512 (square) or 512x256.
'use strict';
const fs = require('fs');
const blp = require('K:/Dark-Chaos/wow.export-main/tools/blp-codec.js');
let n = 0;
for (const line of fs.readFileSync(process.argv[2], 'utf8').split('\n').filter(Boolean)) {
	const [src, size, dst] = line.split(';');
	const [w0, h0] = size.includes('x') ? size.split('x').map(Number) : [+size, +size];
	let cur = fs.readFileSync(src), w = w0, h = h0;
	const mips = [];
	for (;;) {
		mips.push(blp.encodeDXT1(cur, w, h));
		if (w === 1 && h === 1) break;
		cur = blp.boxHalf(cur, w, h);
		w = Math.max(1, w >> 1);
		h = Math.max(1, h >> 1);
	}
	const head = Buffer.alloc(148);
	head.write('BLP2', 0, 'latin1');
	head.writeUInt32LE(1, 4);
	head[8] = 2; head[9] = 0; head[10] = 0; head[11] = 1;
	head.writeUInt32LE(w0, 12);
	head.writeUInt32LE(h0, 16);
	let off = 148 + 1024;
	mips.forEach((m, i) => { head.writeUInt32LE(off, 20 + 4 * i); head.writeUInt32LE(m.length, 84 + 4 * i); off += m.length; });
	fs.writeFileSync(dst, Buffer.concat([head, Buffer.alloc(1024), ...mips]));
	n++;
}
console.log('written', n);
