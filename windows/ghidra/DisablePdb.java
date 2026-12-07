// Pre-script for analyzeHeadless: turn off every PDB analyzer before auto-analysis.
// The stripped DLL has no debug directory and no PDB sits next to it, so nothing could be
// found anyway; this makes sure of it. Prints each option it turns off.
// @category decompbench

import ghidra.app.script.GhidraScript;
import ghidra.framework.options.Options;
import ghidra.program.model.listing.Program;

public class DisablePdb extends GhidraScript {
    @Override
    public void run() throws Exception {
        Options opts = currentProgram.getOptions(Program.ANALYSIS_PROPERTIES);
        int n = 0;
        for (String name : opts.getOptionNames()) {
            // Analyzer on/off switches are top-level boolean options, e.g. "PDB Universal".
            if (name.toUpperCase().contains("PDB") && !name.contains(".")
                    && opts.getType(name) == ghidra.framework.options.OptionType.BOOLEAN_TYPE) {
                setAnalysisOption(currentProgram, name, "false");
                println("decompbench: disabled analyzer: " + name);
                n++;
            }
        }
        if (n == 0) {
            throw new RuntimeException("decompbench: found no PDB analyzer to disable");
        }
    }
}
