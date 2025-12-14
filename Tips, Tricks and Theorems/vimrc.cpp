syntax on
colorscheme torte

set nu
set autoindent
set hlsearch
set ts=4
set sw=4
set guifont=Monospace\16
set smartindent
set smarttab
set expandtab

inore ii <Esc>

iab filein 
\freopen("input.txt", "r", stdin);<CR>

iab fileout 
\freopen("output.txt", "w", stdout);<CR>

