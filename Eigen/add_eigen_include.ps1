param(
    [string]$Root = "$env:USERPROFILE\Desktop"
)

Write-Output "Scanning $Root for .vscode/tasks.json..."

Get-ChildItem -Path $Root -Recurse -Directory -Force -ErrorAction SilentlyContinue | Where-Object { $_.Name -eq '.vscode' } | ForEach-Object {
    $tasksPath = Join-Path $_.FullName 'tasks.json'
    if (Test-Path $tasksPath) {
        try {
            $jsonText = Get-Content $tasksPath -Raw -ErrorAction Stop
            $json = ConvertFrom-Json $jsonText
        } catch {
            Write-Warning "Failed to parse $tasksPath"
            return
        }
        $changed = $false
        for ($i=0; $i -lt $json.tasks.Count; $i++) {
            $task = $json.tasks[$i]
            if ($task.type -eq 'shell') {
                $cmd = $task.command
                if ($cmd -match 'g\+\+' -or $cmd -match 'gcc') {
                    if (-not ($task.args -contains '-IC:/eigen')) {
                        $args = @()
                        if ($task.args.Count -gt 0) { $args += $task.args[0] }
                        $args += '-IC:/eigen'
                        if ($task.args.Count -gt 1) { $args += $task.args[1..($task.args.Count-1)] }
                        $json.tasks[$i].args = $args
                        $changed = $true
                    }
                } elseif ($cmd -match 'cl') {
                    if (-not ($task.args -contains '/I')) {
                        $json.tasks[$i].args = $task.args + @('/I', 'C:\\eigen')
                        $changed = $true
                    } else {
                        $idx = [Array]::IndexOf($task.args, '/I')
                        if ($idx -ge 0) {
                            $hasEigen = ($idx -lt $task.args.Count -and $task.args[$idx+1] -eq 'C:\\eigen')
                            if (-not $hasEigen) {
                                $before = if ($idx -ge 0) { $task.args[0..$idx] } else { @() }
                                $after = if ($idx+1 -lt $task.args.Count) { $task.args[($idx+1)..($task.args.Count-1)] } else { @() }
                                $json.tasks[$i].args = $before + @('C:\\eigen') + $after
                                $changed = $true
                            }
                        }
                    }
                }
            }
        }
        if ($changed) {
            $json | ConvertTo-Json -Depth 10 | Set-Content $tasksPath -Encoding UTF8
            Write-Output "Updated $tasksPath"
        }
    }
}
