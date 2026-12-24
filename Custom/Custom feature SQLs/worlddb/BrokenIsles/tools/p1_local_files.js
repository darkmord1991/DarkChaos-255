/*
	p1_local_files.js - is everything the Broken Isles terrain needs in the LOCAL retail client? Reads only.

	node --require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js p1_local_files.js <zone tiles json> <outJson> [zones|instances]

	zones:      map 1220 ("Troll Raid"), the tiles named in the json ({zone: ["17_28", ...]})
	instances:  the 18 instance maps, every tile the WDT flags, or the one building of a map without tiles
	For each tile: root, obj0, obj1, tex0 present and not a zero-filled placeholder; then every WMO (with its groups) and
	M2 that obj0 / obj1 place. Uses the headless CASC reader of the Pandaria step 0 (casc_boot.js). Blocks the network.
*/
'use strict';
const fs = require('fs');
const S = 'K:/tmp/pandaria_step0/terrain_casc/scripts/';
const { boot } = require(S + 'casc_boot.js');
const { parseWDT, parseWMORoot } = require(S + 'chunks.js');
const INST = { 1456: 'nagadungeon', 1493: 0, 1466: 0, 1501: 0, 1544: 0, 1458: 0, 1477: 0, 1492: 0, 1571: 0, 1516: 0, 1651: 0,
	1677: 0, 1753: 0, 1520: 0, 1648: 0, 1530: 0, 1676: 0, 1712: 0 };

function placed(buf) {
	const wmo = new Set(), m2 = new Set();
	for (let p = 0; p + 8 <= buf.length;) {
		const id = buf.toString('latin1', p, p + 4).split('').reverse().join('');
		const n = buf.readUInt32LE(p + 4), e = Math.min(p + 8 + n, buf.length);
		if (id === 'MDDF') for (let q = p + 8; q + 36 <= e; q += 36) { if (buf.readUInt16LE(q + 34) & 0x40) m2.add(buf.readUInt32LE(q)); }
		if (id === 'MODF') for (let q = p + 8; q + 64 <= e; q += 64) { if (buf.readUInt16LE(q + 56) & 0x8) wmo.add(buf.readUInt32LE(q)); }
		p = p + 8 + n;
	}
	return { wmo, m2 };
}

(async () => {
	const [tilesJson, outJson, mode] = process.argv.slice(2);
	const B = boot({ locale: 'enUS' });
	B.loadListfile();
	const casc = await B.openCasc('wow');
	const base = casc.constructor.prototype.__proto__;
	const cache = new Map();
	async function there(fdid) {			// index only: quick
		if (!cache.has(fdid)) {
			let s;
			try { const k = await base.getFile.call(casc, fdid); s = casc.localIndexes.has(k.substring(0, 18)) ? 'local' : 'notlocal'; }
			catch (e) { s = /root/.test(e.message) ? 'notinroot' : 'error'; }
			cache.set(fdid, s);
		}
		return cache.get(fdid);
	}
	const name = (id) => B.lf_id2name.get(id) || String(id);
	const wmoSeen = new Map();
	async function wmo(id) {
		if (wmoSeen.has(id)) return wmoSeen.get(id);
		const r = { root: await there(id), groups: 0, missing: [] };
		wmoSeen.set(id, r);
		if (r.root !== 'local') { r.missing.push(name(id)); return r; }
		try {
			const w = parseWMORoot(await B.readLocal(casc, id));
			for (const g of w.gfid) if (g) { r.groups++; if (await there(g) !== 'local') r.missing.push(name(g)); }
		} catch (e) { r.missing.push(name(id) + ' ' + e.message.slice(0, 60)); }
		return r;
	}
	async function run(label, dir, only) {
		const id = B.lf_name2id.get(`world/maps/${dir}/${dir}.wdt`);
		const out = { label, dir, wdt: id ? await there(id) : 'not in list', tiles: 0, files: 0, filesMissing: [], wmos: 0, groups: 0, m2s: 0, missing: [] };
		if (out.wdt !== 'local') return out;
		const wdt = parseWDT(await B.readLocal(casc, id));
		const W = new Set(), M = new Set();
		if (wdt.modf && wdt.modf.length && !wdt.main.length) W.add(wdt.modf[0].nameId);
		const flagged = new Set(wdt.main.map((t) => `${t.x}_${t.y}`));
		const list = only ? only.filter((k) => flagged.has(k)) : [...flagged];
		out.notInMap = only ? only.filter((k) => !flagged.has(k)) : [];
		for (const k of list) {
			out.tiles++;
			const maid = wdt.maid && wdt.maid.get(k);
			for (let i = 0; i < 4; i++) {
				const f = maid ? maid[i] : B.lf_name2id.get(`world/maps/${dir}/${dir}_${k}${['', '_obj0', '_obj1', '_tex0'][i]}.adt`);
				if (!f) continue;
				out.files++;
				const s = await there(f);
				if (s !== 'local') { out.filesMissing.push(`${k}:${i}:${s}`); continue; }
				if (i === 1 || i === 2) {
					try { const p = placed(await B.readLocal(casc, f)); p.wmo.forEach((x) => W.add(x)); p.m2.forEach((x) => M.add(x)); }
					catch (e) { out.filesMissing.push(`${k}:${i}:${e.message.slice(0, 40)}`); }
				}
			}
		}
		for (const w of W) { const r = await wmo(w); out.wmos++; out.groups += r.groups; out.missing.push(...r.missing); }
		for (const m of M) { out.m2s++; if (await there(m) !== 'local') out.missing.push(name(m)); }
		out.wmoList = [...W].map(name); out.m2List = [...M].map(name);
		return out;
	}
	const res = [];
	if (mode !== 'instances') {
		const z = JSON.parse(fs.readFileSync(tilesJson, 'utf8'));
		for (const k of Object.keys(z)) res.push(await run(k, 'troll raid', z[k]));
	} else {
		const dirs = JSON.parse(fs.readFileSync(tilesJson, 'utf8'));
		for (const id of Object.keys(INST)) res.push(await run(id, dirs[id], null));
	}
	fs.writeFileSync(outJson, JSON.stringify(res, null, 1));
	for (const r of res) console.log(`${r.label} (${r.dir}): wdt ${r.wdt}, tiles ${r.tiles}, files ${r.files - r.filesMissing.length}/${r.files}, ` +
		`buildings ${r.wmos} with ${r.groups} groups, models ${r.m2s}, not local ${r.missing.length}` +
		(r.missing.length ? ' e.g. ' + r.missing.slice(0, 3).join(', ') : '') + (r.filesMissing.length ? ' FILES ' + r.filesMissing.slice(0, 4) : '') +
		(r.notInMap && r.notInMap.length ? ' not in map ' + r.notInMap : ''));
})().catch((e) => { console.error(e.stack || e); process.exit(1); });
