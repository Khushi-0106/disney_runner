# Launch Disney: Run Through the Stories
Set-Location -LiteralPath $PSScriptRoot
$env:PATH = "C:\Users\PC\AppData\Local\Python\bin;" + $env:PATH
& "C:\Users\PC\AppData\Local\Python\bin\python.exe" main.py @args

