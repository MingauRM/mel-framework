-- local file = require("@mel/file") -- <- REQUIRE NOT IMPLEMENTED, i'm using `file` as a global instead.

local fileName = "/hello.txt"

if not file.exists(file.root() .. fileName) then
	file.newfile(file.root() .. fileName)
end

file.write(file.root() .. fileName, "Hello, World!")
local fileData = file.read(file.root() .. fileName)

print(buffer.tostring(fileData))
