// Optional pre-script (decompile_ghidra.py --no-function-id): turn off Function ID, the
// analyzer that names functions by matching them against Ghidra's databases of known
// library code. Used to measure how much of Ghidra's naming comes from those databases.
// @category decompbench

import ghidra.app.script.GhidraScript;

public class DisableFunctionId extends GhidraScript {
    @Override
    public void run() throws Exception {
        setAnalysisOption(currentProgram, "Function ID", "false");
        println("decompbench: disabled analyzer: Function ID");
    }
}
