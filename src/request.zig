const std = @import("std");
const http = @import("http.zig");

pub const Request = struct {
    method: []const u8,
    path: []const u8,
    version: []const u8,
    headers: http.Headers,
    body_stream: ?*std.Io.Reader,

    pub fn header(self: *const Request, name: []const u8) ?[]const u8 {
        return null;
    }
};
