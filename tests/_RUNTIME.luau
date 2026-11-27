print(_RUNTIME.name)
print(_RUNTIME.version.display)

if _RUNTIME.name == "mel" then
	print("The current runtime is Mel!")
elseif _RUNTIME.name == "luwow" then
	print("The current runtime is Luwow!")
end
