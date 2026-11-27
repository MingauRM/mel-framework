local audio = {}

export type audiotrack = {}
export type audiolib = {
	load: (audiobuf: buffer) -> audiotrack,
	play: (track: audiotrack) -> (),
	stop: (track: audiotrack) -> (),

	pause: (track: audiotrack) -> (),
	resume: (track: audiotrack) -> (),

	setvolume: (track: audiotrack, volume: number) -> (),
	setpitch: (track: audiotrack, pitch: number) -> (),
	setpan: (track: audiotrack, pan: number) -> (),
	setlooping: (track: audiotrack, shouldLoop: boolean) -> (),

	isplaying: (track: audiotrack) -> boolean,

	-- setspeed: (track: audiotrack, speed: number) -> (),
}

return audio :: audiolib
