// Post-script for analyzeHeadless: decompile every answer-key function of the stripped DLL.
//
// Args: <funcmap.json> <out.json> <timeout seconds>
// Writes out.json in the format of the Linux pilot's dec-angr-*.json:
//   {name: {"addr": rva, "code": str|null, "error": str|null, "seconds": float,
//           "created_by_harness": bool, "ghidra_name": str, "ghidra_size": int}}
// and out.json's sibling *.meta.json with the Ghidra version and every analysis option.
// Only addresses are taken from the answer key, never names or types.
// @category decompbench

import com.google.gson.Gson;
import com.google.gson.GsonBuilder;
import com.google.gson.JsonArray;
import com.google.gson.JsonElement;
import com.google.gson.JsonObject;
import com.google.gson.JsonParser;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.framework.Application;
import ghidra.framework.options.Options;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Program;

import java.io.FileReader;
import java.io.FileWriter;
import java.io.Writer;
import java.nio.charset.StandardCharsets;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.TreeMap;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String fmapPath = args[0], outPath = args[1];
        int timeout = Integer.parseInt(args[2]);
        JsonArray fmap;
        try (FileReader r = new FileReader(fmapPath, StandardCharsets.UTF_8)) {
            fmap = JsonParser.parseReader(r).getAsJsonArray();
        }
        Address base = currentProgram.getImageBase();
        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        Map<String, Object> out = new LinkedHashMap<>();
        int ok = 0, total = 0;
        for (JsonElement e : fmap) {
            JsonObject rec = e.getAsJsonObject();
            if (!rec.get("in_binary").getAsBoolean()) continue;
            total++;
            // Output is keyed like the funcmap: the name, or file:name if not unique.
            String name = (rec.has("key") ? rec.get("key") : rec.get("name")).getAsString();
            long rva = rec.get("addr").getAsLong();
            Map<String, Object> o = new LinkedHashMap<>();
            o.put("addr", rva);
            o.put("code", null);
            o.put("error", null);
            o.put("created_by_harness", false);
            long t0 = System.nanoTime();
            Address a = base.add(rva);
            Function f = getFunctionAt(a);
            if (f == null) {
                Function inside = getFunctionContaining(a);
                if (inside != null) {
                    o.put("note", "address is inside Ghidra's function " + inside.getName()
                            + " at " + inside.getEntryPoint());
                }
                // Ghidra's analysis found no function here. Disassemble from the address first
                // so the new function gets its real body, then create it.
                disassemble(a);
                f = createFunction(a, null);
                o.put("created_by_harness", f != null);
            }
            if (f == null) {
                o.put("error", "no function at this address in the decompiler's analysis");
            } else {
                o.put("ghidra_name", f.getName());
                // Where the name came from: DEFAULT (FUN_...), IMPORTED (export table),
                // ANALYSIS (e.g. Function ID matched known library code), USER_DEFINED.
                o.put("ghidra_name_source", f.getSymbol().getSource().toString());
                o.put("ghidra_size", f.getBody().getNumAddresses());
                DecompileResults res = ifc.decompileFunction(f, timeout, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    o.put("code", res.getDecompiledFunction().getC());
                    ok++;
                } else {
                    String msg = res == null ? "no result" : res.getErrorMessage();
                    o.put("error", (msg == null || msg.isEmpty()) ? "decompiler produced no code"
                            : msg.trim());
                }
            }
            o.put("seconds", Math.round((System.nanoTime() - t0) / 1e7) / 100.0);
            out.put(name, o);
        }
        ifc.dispose();
        Gson gson = new GsonBuilder().setPrettyPrinting().serializeNulls().disableHtmlEscaping()
                .create();
        try (Writer w = new FileWriter(outPath, StandardCharsets.UTF_8)) {
            gson.toJson(out, w);
        }
        Map<String, Object> meta = new LinkedHashMap<>();
        meta.put("ghidra_version", Application.getApplicationVersion());
        meta.put("ghidra_release", Application.getApplicationReleaseName());
        meta.put("java_version", System.getProperty("java.version"));
        meta.put("program", currentProgram.getName());
        meta.put("image_base", base.toString());
        meta.put("decompile_timeout_s", timeout);
        Options opts = currentProgram.getOptions(Program.ANALYSIS_PROPERTIES);
        Map<String, String> optMap = new TreeMap<>();
        for (String n : opts.getOptionNames()) {
            Object v = opts.getObject(n, null);
            optMap.put(n, v == null ? null : v.toString());
        }
        meta.put("analysis_options", optMap);
        try (Writer w = new FileWriter(outPath.replaceAll("\\.json$", "") + ".meta.json",
                StandardCharsets.UTF_8)) {
            gson.toJson(meta, w);
        }
        println("decompbench: decompiled " + ok + "/" + total + " functions");
    }
}
