local file = {}

export type filelib = {
	root: () -> string,
	appdata: () -> string,

	exists: (path: string) -> boolean,
	isfile: (path: string) -> boolean,
	isdir: (path: string) -> boolean,

	parentof: (path: string) -> string,
	childrenof: (dir: string) -> { string },
	descendantsof: (dir: string) -> { string },

	write: ((file: string, data: string) -> ()) & ((file: string, data: buffer) -> ()),
	read: (file: string) -> buffer,

	newdir: (path: string) -> (),
	newfile: (path: string) -> (),

	copy: (from: string, to: string) -> (),
	move: (from: string, to: string) -> (),
	remove: (path: string) -> (),
}

return file :: filelib
