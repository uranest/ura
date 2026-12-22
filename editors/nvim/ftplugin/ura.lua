vim.bo.commentstring = "// %s"
vim.bo.shiftwidth = 4
vim.bo.tabstop = 4
vim.bo.softtabstop = 4
vim.bo.expandtab = true

if vim.fn.executable("ura-lsp") == 1 then
    vim.lsp.start({
        name = "ura-lsp",
        cmd = { "ura-lsp" },
        root_dir = vim.fs.root(0, { "ura.lock", ".git" }) or vim.fn.getcwd(),
    })
end
