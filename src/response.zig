const std = @import("std");
const http = @import("http.zig");

pub const Response = struct {
    writer: std.Io.Writer,
    status: u16,
    headers: http.Headers,
    chunked: bool,

    pub fn setStatus(self: *Response, code: u16) void {}
    pub fn setHeader(self: *Response, name: []const u8, value: []const u8) !void {return error.UnImplemented;}
    pub fn write(self: *Response, data: []const u8) !void {
        return error.Unimplemented;
    }
    pub fn writeChunk(self: *Response, data: []const u8) !void {
        return error.Unimplemented;
    }
    pub fn end(self: *Response) !void {
        return error.Unimplemented;
    }
}