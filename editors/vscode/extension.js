// Zero-dependency VS Code extension host for GujaratiLang (v4.9.0 Vidya-IDE)
const vscode = require("vscode");
const { spawn } = require("child_process");

function runGujaratiExpr(expr, cb) {
  const proc = spawn("gujarati", ["-e", expr], { shell: true });
  let out = "";
  proc.stdout.on("data", (d) => { out += d.toString("utf8"); });
  proc.on("error", () => cb(null));
  proc.on("close", (code) => cb(code === 0 ? out.trim() : null));
}

function activate(context) {
  const diagnostics = vscode.languages.createDiagnosticCollection("gujarati");
  context.subscriptions.push(diagnostics);

  const validateDoc = (doc) => {
    if (!doc || doc.languageId !== "gujarati") return;
    const text = doc.getText();
    const diags = [];
    let braces = 0;
    const lines = text.split(/\r?\n/);
    lines.forEach((line, idx) => {
      for (const ch of line) {
        if (ch === "{") braces++;
        else if (ch === "}") {
          braces--;
          if (braces < 0) {
            diags.push(new vscode.Diagnostic(
              new vscode.Range(idx, 0, idx, line.length),
              "Unexpected closing brace '}'",
              vscode.DiagnosticSeverity.Error
            ));
            braces = 0;
          }
        }
      }
    });
    if (braces > 0) {
      const last = Math.max(0, lines.length - 1);
      diags.push(new vscode.Diagnostic(
        new vscode.Range(last, 0, last, (lines[last] || "").length),
        "Unclosed '{' block",
        vscode.DiagnosticSeverity.Error
      ));
    }
    diagnostics.set(doc.uri, diags);
  };

  context.subscriptions.push(
    vscode.workspace.onDidOpenTextDocument(validateDoc),
    vscode.workspace.onDidChangeTextDocument((e) => validateDoc(e.document)),
    vscode.languages.registerDocumentSymbolProvider("gujarati", {
      provideDocumentSymbols(doc) {
        const syms = [];
        const lines = doc.getText().split(/\r?\n/);
        lines.forEach((line, idx) => {
          const m = line.match(/^\s*(?:kary|function|કાર્ય|varg|class|વર્ગ)\s+([A-Za-z0-9_\u0A80-\u0AFF]+)/);
          if (m) {
            const isClass = /^\s*(?:varg|class|વર્ગ)/.test(line);
            const range = new vscode.Range(idx, 0, idx, line.length);
            syms.push(new vscode.DocumentSymbol(
              m[1],
              isClass ? "class" : "function",
              isClass ? vscode.SymbolKind.Class : vscode.SymbolKind.Function,
              range,
              range
            ));
          }
        });
        return syms;
      }
    }),
    vscode.languages.registerHoverProvider("gujarati", {
      provideHover(doc, pos) {
        const range = doc.getWordRangeAtPosition(pos);
        if (!range) return null;
        const word = doc.getText(range);
        const docs = {
          sarthi_goal_plan: "S.A.R.T.H.I. neuro-symbolic autonomous goal planner (zero external AI).",
          api_load_bench: "Vega-Doot parallel API load benchmarker returning p50/p95/p99 and RPS.",
          api_run_collection: "Vega-Doot CI runner executing Postman/OpenAPI/array request suites with assertions.",
          vm_compile: "Veg-VM v2 pure C99 bytecode compiler supporting loops, branches & GJBC chunks.",
          gguf_run_forward: "Satya-GGUF v2 binary GGUF forward pass supporting F32, Q8_0, and Q4_0.",
          blender_prompt_to_scene: "Chalachitra zero-UI prompt-to-Blender 3D animation scene generator.",
          blender_export_script: "Chalachitra standalone bpy script & H.264 MP4 render config exporter."
        };
        if (docs[word]) return new vscode.Hover(docs[word]);
        return null;
      }
    })
  );

  vscode.workspace.textDocuments.forEach(validateDoc);
  // Probe CLI availability quietly
  runGujaratiExpr("", () => {});
}

function deactivate() {}

module.exports = { activate, deactivate };
