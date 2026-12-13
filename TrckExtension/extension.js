const vscode = require("vscode");

function activate(context)
{
    const diagnostics =
        vscode.languages.createDiagnosticCollection("trck");

    context.subscriptions.push(diagnostics);

    function update(document)
    {
        if (document.languageId !== "trck")
            return;

        const range = new vscode.Range(0, 0, 0, 1);

        const diagnostic = new vscode.Diagnostic(range,"Test diagnostic from Trck",vscode.DiagnosticSeverity.Error);

        diagnostic.source = "Trck";

        diagnostics.set(document.uri, [diagnostic]);
    }

    context.subscriptions.push(
        vscode.workspace.onDidOpenTextDocument(update)
    );

    for (const document of vscode.workspace.textDocuments)
        update(document);
}

module.exports = { activate };