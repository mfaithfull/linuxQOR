l-directive (grammar lines 537-565): the line-level directive dispatcher. The
phase machine classifies the directive name, then scans the %YAML version, the
%TAG handle and prefix, or the reserved-directive parameters inline, reusing the
version, tag-handle and comment-line probes from states/base. The separate
name/parameter and reserved-directive state classes were removed as
unreachable duplicates of that inline scan.
